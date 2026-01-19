#include "../include/Simulator.hpp"
#include <algorithm>
#include <queue>
#include <iostream>
#include <limits>
#include <unordered_map>
#include <random>
#include <cmath>

using namespace std;

static int nextArrivalIndex(const vector<Process> &procs, int time, const vector<bool> &inSystem)
{
    int n = (int)procs.size();
    int na = numeric_limits<int>::max();
    for (int i = 0; i < n; i++)
    {
        if (!inSystem[i])
            na = min(na, procs[i].arrivalTime);
    }
    return na;
}

SimulatorResult Simulator::run(vector<Process> processes, Policy policy, int quantum, bool verbose)
{
    int n = (int)processes.size();
    // initialize
    for (auto &p : processes)
    {
        p.currentBurstIndex = 0;
        p.remainingBurstTime = (p.bursts.empty() ? 0 : p.bursts[0].timeNeeded);
        p.finishTime = -1;
        p.startTime = -1;
        p.totalCpuTime = 0;
        p.totalWaiting = 0;
        p.passValue = 0.0;
        p.stride = (p.tickets > 0) ? (1000000.0 / p.tickets) : 1e9; // large stride if zero tickets
        for (auto &b : p.bursts)
            if (b.isCpu)
                p.totalCpuTime += b.timeNeeded;
    }

    int time = 0;
    vector<int> timeline;
    timeline.reserve(10000);

    vector<bool> arrived(n, false);
    vector<bool> finished(n, false);
    int finishedCount = 0;
    int cpuBusy = 0;

    // track per-process cpu served
    vector<int> cpuServed(n, 0);

    queue<int> readyQ;
    int mlfqLevelsCount = 3;
    vector<vector<int>> mlfqLevels(mlfqLevelsCount);
    vector<int> mlfqQuantum = {2, 4, 8};

    vector<pair<int, int>> waiting; // IO waiting (idx, remainingIO)
    std::mt19937 rng(123456);

    auto addArrivals = [&](int t)
    {
        for (int i = 0; i < n; i++)
        {
            if (!arrived[i] && processes[i].arrivalTime <= t)
            {
                arrived[i] = true;
                processes[i].passValue = 0.0;
                if (!processes[i].isFinished())
                {
                    if (processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                    {
                        if (policy == Policy::MLFQ)
                        {
                            mlfqLevels[0].push_back(i);
                        }
                        else
                        {
                            readyQ.push(i);
                        }
                    }
                    else
                    {
                        waiting.emplace_back(i, processes[i].bursts[processes[i].currentBurstIndex].timeNeeded);
                    }
                }
            }
        }
    };

    addArrivals(0);

    int running = -1;
    int runningRem = 0;
    int rrSlice = 0;
    int mlfqLevelRunning = -1;

    auto anyReadyInMLFQ = [&]()
    { for(auto &v: mlfqLevels) if(!v.empty()) return true; return false; };

    auto select_next = [&]() -> int
    {
        if (policy == Policy::FCFS || policy == Policy::RR)
        {
            if (!readyQ.empty())
                return readyQ.front();
            return -1;
        }
        if (policy == Policy::SJF)
        {
            int best = -1, bestT = numeric_limits<int>::max();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    int t = processes[i].bursts[processes[i].currentBurstIndex].timeNeeded;
                    if (t < bestT)
                    {
                        bestT = t;
                        best = i;
                    }
                }
            }
            return best;
        }
        if (policy == Policy::SRTF)
        {
            int best = -1, bestRem = numeric_limits<int>::max();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    int rem = processes[i].remainingBurstTime;
                    if (rem < bestRem)
                    {
                        bestRem = rem;
                        best = i;
                    }
                }
            }
            return best;
        }
        if (policy == Policy::PRIORITY)
        {
            int best = -1, bestP = numeric_limits<int>::max();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    int pr = processes[i].priority;
                    if (pr < bestP)
                    {
                        bestP = pr;
                        best = i;
                    }
                }
            }
            return best;
        }
        if (policy == Policy::MLFQ)
        {
            for (int lvl = 0; lvl < mlfqLevelsCount; ++lvl)
            {
                auto &vec = mlfqLevels[lvl];
                if (!vec.empty())
                    return vec.front();
            }
            return -1;
        }
        if (policy == Policy::LOTTERY)
        {
            int totalTickets = 0;
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    totalTickets += max(0, processes[i].tickets);
                }
            }
            if (totalTickets == 0)
                return -1;
            std::uniform_int_distribution<int> dist(1, totalTickets);
            int pick = dist(rng);
            int acc = 0;
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    acc += max(0, processes[i].tickets);
                    if (pick <= acc)
                        return i;
                }
            }
            return -1;
        }
        if (policy == Policy::STRIDE)
        {
            int best = -1;
            double bestPass = numeric_limits<double>::infinity();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    if (processes[i].passValue < bestPass)
                    {
                        bestPass = processes[i].passValue;
                        best = i;
                    }
                }
            }
            return best;
        }
        if (policy == Policy::EDF)
        {
            int best = -1;
            int bestDead = numeric_limits<int>::max();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    int d = processes[i].deadline;
                    if (d >= 0 && d < bestDead)
                    {
                        bestDead = d;
                        best = i;
                    }
                    if (d < 0 && best == -1)
                        best = i;
                }
            }
            return best;
        }
        if (policy == Policy::RMS)
        {
            int best = -1;
            int bestPeriod = numeric_limits<int>::max();
            for (int i = 0; i < n; i++)
            {
                if (arrived[i] && !finished[i] && !processes[i].isFinished() && processes[i].bursts[processes[i].currentBurstIndex].isCpu)
                {
                    int p = processes[i].period;
                    if (p > 0 && p < bestPeriod)
                    {
                        bestPeriod = p;
                        best = i;
                    }
                    if (p == 0 && best == -1)
                        best = i;
                }
            }
            return best;
        }
        return -1;
    };

    auto remove_from_ready = [&](int idx)
    {
        queue<int> tmp;
        while (!readyQ.empty())
        {
            int v = readyQ.front();
            readyQ.pop();
            if (v != idx)
                tmp.push(v);
        }
        readyQ = move(tmp);
        for (auto &vec : mlfqLevels)
        {
            vec.erase(remove(vec.begin(), vec.end(), idx), vec.end());
        }
    };

    // simulation loop
    while (finishedCount < n)
    {
        addArrivals(time);

        // decrement IO waiting
        for (size_t i = 0; i < waiting.size();)
        {
            waiting[i].second -= 1;
            if (waiting[i].second <= 0)
            {
                int pid = waiting[i].first;
                processes[pid].currentBurstIndex++;
                if (!processes[pid].isFinished())
                {
                    processes[pid].remainingBurstTime = processes[pid].bursts[processes[pid].currentBurstIndex].timeNeeded;
                    if (policy == Policy::MLFQ)
                    {
                        mlfqLevels[0].push_back(pid);
                    }
                    else
                    {
                        readyQ.push(pid);
                    }
                }
                else
                {
                    processes[pid].finishTime = time + 1;
                    finished[pid] = true;
                    finishedCount++;
                }
                waiting.erase(waiting.begin() + i);
            }
            else
                ++i;
        }

        // update waiting time for processes in ready queues
        vector<bool> inReady(n, false);
        queue<int> copy = readyQ;
        while (!copy.empty())
        {
            inReady[copy.front()] = true;
            copy.pop();
        }
        for (auto &vec : mlfqLevels)
            for (int idx : vec)
                inReady[idx] = true;
        for (int i = 0; i < n; i++)
            if (inReady[i])
                processes[i].totalWaiting += 1.0;

        int pick = select_next();
        bool preempt = false;
        if (running != -1 && pick != -1 && pick != running)
        {
            if (policy == Policy::SRTF || policy == Policy::STRIDE || policy == Policy::LOTTERY || policy == Policy::EDF)
            {
                preempt = true;
            }
        }

        if (running == -1 || preempt)
        {
            if (preempt && running != -1 && runningRem > 0)
            {
                if (policy == Policy::MLFQ)
                {
                    mlfqLevels[mlfqLevelRunning].insert(mlfqLevels[mlfqLevelRunning].end(), running);
                }
                else
                {
                    readyQ.push(running);
                }
            }
            // choose new running
            if (policy == Policy::FCFS)
            {
                if (!readyQ.empty())
                {
                    running = readyQ.front();
                    readyQ.pop();
                    runningRem = processes[running].remainingBurstTime;
                    if (processes[running].startTime == -1)
                        processes[running].startTime = time;
                }
                else
                {
                    running = -1;
                    runningRem = 0;
                }
            }
            else if (policy == Policy::RR)
            {
                if (!readyQ.empty())
                {
                    running = readyQ.front();
                    readyQ.pop();
                    runningRem = processes[running].remainingBurstTime;
                    rrSlice = min(quantum, runningRem);
                    if (processes[running].startTime == -1)
                        processes[running].startTime = time;
                }
                else
                {
                    running = -1;
                    runningRem = 0;
                }
            }
            else if (policy == Policy::MLFQ)
            {
                int lvlPicked = -1, idxPicked = -1;
                for (int lvl = 0; lvl < mlfqLevelsCount; ++lvl)
                {
                    if (!mlfqLevels[lvl].empty())
                    {
                        lvlPicked = lvl;
                        idxPicked = mlfqLevels[lvl].front();
                        mlfqLevels[lvl].erase(mlfqLevels[lvl].begin());
                        break;
                    }
                }
                if (idxPicked != -1)
                {
                    running = idxPicked;
                    runningRem = processes[running].remainingBurstTime;
                    mlfqLevelRunning = lvlPicked;
                    if (processes[running].startTime == -1)
                        processes[running].startTime = time;
                    rrSlice = min(mlfqQuantum[mlfqLevelRunning], runningRem);
                }
                else
                {
                    running = -1;
                    runningRem = 0;
                    mlfqLevelRunning = -1;
                }
            }
            else if (policy == Policy::STRIDE || policy == Policy::LOTTERY)
            {
                if (pick != -1)
                {
                    running = pick;
                    runningRem = processes[running].remainingBurstTime;
                    if (processes[running].startTime == -1)
                        processes[running].startTime = time;
                }
                else
                {
                    running = -1;
                    runningRem = 0;
                }
            }
            else
            { // EDF, RMS, SJF, SRTF, PRIORITY
                if (pick != -1)
                {
                    remove_from_ready(pick);
                    running = pick;
                    runningRem = processes[running].remainingBurstTime;
                    if (processes[running].startTime == -1)
                        processes[running].startTime = time;
                }
                else
                {
                    running = -1;
                    runningRem = 0;
                }
            }
        }

        // run one unit
        if (running != -1)
        {
            runningRem -= 1;
            processes[running].remainingBurstTime -= 1;
            cpuBusy += 1;
            timeline.push_back(processes[running].pid);

            // track per-process CPU served
            cpuServed[running] += 1;

            if (policy == Policy::STRIDE)
            {
                processes[running].passValue += processes[running].stride;
            }

            if (policy == Policy::RR)
                rrSlice -= 1;
            if (policy == Policy::MLFQ && mlfqLevelRunning >= 0)
                rrSlice -= 1;

            if (processes[running].remainingBurstTime <= 0)
            {
                processes[running].currentBurstIndex++;
                if (processes[running].isFinished())
                {
                    processes[running].finishTime = time + 1;
                    finished[running] = true;
                    finishedCount++;
                }
                else
                {
                    int ioTime = processes[running].bursts[processes[running].currentBurstIndex].timeNeeded;
                    waiting.emplace_back(running, ioTime);
                }
                running = -1;
                runningRem = 0;
                mlfqLevelRunning = -1;
            }
            else
            {
                if (policy == Policy::RR && rrSlice <= 0)
                {
                    readyQ.push(running);
                    running = -1;
                    runningRem = 0;
                }
                if (policy == Policy::MLFQ && rrSlice <= 0 && mlfqLevelRunning >= 0)
                {
                    int cur = mlfqLevelRunning;
                    int dest = min(cur + 1, mlfqLevelsCount - 1);
                    mlfqLevels[dest].push_back(running);
                    running = -1;
                    runningRem = 0;
                    mlfqLevelRunning = -1;
                }
            }
        }
        else
        {
            timeline.push_back(0);
        }

        time += 1;

        bool anyReady = (!readyQ.empty()) || running != -1 || !waiting.empty() || anyReadyInMLFQ();
        if (!anyReady)
        {
            int na = nextArrivalIndex(processes, time, arrived);
            if (na != numeric_limits<int>::max())
            {
                int jumpTo = processes[na].arrivalTime;
                if (jumpTo > time)
                {
                    int idleUnits = jumpTo - time;
                    for (int k = 0; k < idleUnits; k++)
                        timeline.push_back(0);
                    time = jumpTo;
                }
                addArrivals(time);
            }
        }

        if (time > 1000000)
            break;
    } // end simulation loop

    // compute metrics
    double totalTurnaround = 0, totalWaiting = 0;
    int completed = 0;
    int deadlineMisses = 0;
    double totalLateness = 0.0;
    for (int i = 0; i < n; i++)
    {
        if (processes[i].finishTime != -1)
        {
            totalTurnaround += (processes[i].finishTime - processes[i].arrivalTime);
            totalWaiting += processes[i].totalWaiting;
            completed++;
            if (processes[i].deadline >= 0)
            {
                int lateness = processes[i].finishTime - processes[i].deadline;
                if (lateness > 0)
                {
                    deadlineMisses++;
                    totalLateness += lateness;
                }
            }
        }
    }
    double makespan = (double)timeline.size();
    SimulatorResult res;
    res.cpuUtilization = makespan > 0 ? (double)cpuBusy / makespan : 0.0;
    res.throughput = makespan > 0 ? (1000.0 * completed) / makespan : 0.0;
    res.avgTurnaround = completed ? totalTurnaround / completed : 0.0;
    res.avgWaiting = completed ? totalWaiting / completed : 0.0;
    res.timeline = timeline;
    res.makespan = (int)timeline.size();
    res.perProcessCpu = cpuServed;

    // compute Jain's fairness index over CPU shares (non-zero processes only)
    vector<double> shares;
    for (int i = 0; i < n; i++)
    {
        shares.push_back(makespan > 0 ? cpuServed[i] / makespan : 0.0);
    }
    double sum = 0.0, sumsq = 0.0;
    for (double v : shares)
    {
        sum += v;
        sumsq += v * v;
    }
    if (sum == 0.0)
        res.jainFairness = 1.0;
    else
        res.jainFairness = (sum * sum) / (n * sumsq);

    res.deadlineMisses = deadlineMisses;
    res.avgLateness = (deadlineMisses > 0) ? (totalLateness / deadlineMisses) : 0.0;

    if (verbose)
    {
        cout << "Simulation finished at t=" << res.makespan << "\n";
        cout << "CPU busy=" << cpuBusy << " CPU util=" << res.cpuUtilization << "\n";
        cout << "Jain fairness=" << res.jainFairness << " deadlineMisses=" << res.deadlineMisses << " avgLateness=" << res.avgLateness << "\n";
    }
    return res;
}
