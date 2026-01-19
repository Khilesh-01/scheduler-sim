#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <map>
#include <cstdlib>
#include "../include/Process.hpp"
#include "../include/Burst.hpp"
#include "../include/Simulator.hpp"

using namespace std;

static vector<Process> loadWorkloadFromFile(const string &path)
{
    vector<Process> res;
    ifstream in(path);
    if (!in)
        return res;

    string line;
    while (getline(in, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        stringstream ss(line);
        string pid_s, arrival_s, pr_s, tickets_s, dead_s, period_s, bursts_s;
        if (!getline(ss, pid_s, ','))
            continue;
        getline(ss, arrival_s, ',');
        getline(ss, pr_s, ',');
        getline(ss, tickets_s, ',');
        getline(ss, dead_s, ',');
        getline(ss, period_s, ',');
        getline(ss, bursts_s);

        auto safe_stoi = [](const string &s, int def = 0)
        {
            return s.empty() ? def : stoi(s);
        };

        int pid = safe_stoi(pid_s);
        int at = safe_stoi(arrival_s);
        int pr = safe_stoi(pr_s);
        Process p(pid, at, pr);
        p.tickets = safe_stoi(tickets_s);
        p.deadline = safe_stoi(dead_s);
        p.period = safe_stoi(period_s);

        // parse bursts: C:5;I:3;C:4
        stringstream bs(bursts_s);
        string tok;
        while (getline(bs, tok, ';'))
        {
            if (tok.size() < 3)
                continue;
            size_t col = tok.find(':');
            if (col == string::npos)
                continue;
            char k = tok[0];
            int val = safe_stoi(tok.substr(col + 1));
            p.bursts.emplace_back(k == 'C' || k == 'c', val);
        }

        res.push_back(p);
    }
    return res;
}

int main(int argc, char **argv)
{
    cout << "Scheduler comparison runner\n";

    // ---- Parse CLI arguments ----
    string algo, workloadPath, outdir = "../output/";
    int procs = 1, quantum = 1;

    for (int i = 1; i < argc; ++i)
    {
        string arg = argv[i];
        if (arg == "--algo" && i + 1 < argc)
            algo = argv[++i];
        else if (arg == "--procs" && i + 1 < argc)
            procs = stoi(argv[++i]);
        else if (arg == "--quantum" && i + 1 < argc)
            quantum = stoi(argv[++i]);
        else if (arg == "--outdir" && i + 1 < argc)
            outdir = argv[++i];
        else if (arg == "--workload" && i + 1 < argc)
            workloadPath = argv[++i];
    }

    if (algo.empty())
    {
        cerr << "ERROR: Missing --algo\n";
        return 1;
    }

    // normalize algo name to uppercase
    for (auto &c : algo)
        c = toupper(c);

    // Map string to enum Policy
    map<string, Policy> policyMap = {
        {"FCFS", Policy::FCFS}, {"SJF", Policy::SJF}, {"SRTF", Policy::SRTF}, {"RR", Policy::RR}, {"PRIORITY", Policy::PRIORITY}, {"MLFQ", Policy::MLFQ}, {"LOTTERY", Policy::LOTTERY}, {"STRIDE", Policy::STRIDE}, {"EDF", Policy::EDF}, {"RMS", Policy::RMS}};

    if (policyMap.find(algo) == policyMap.end())
    {
        cerr << "ERROR: Unknown algo " << algo << "\n";
        return 1;
    }

    // ---- Load workload ----
    vector<Process> procsVec;
    if (!workloadPath.empty())
    {
        procsVec = loadWorkloadFromFile(workloadPath);
        if (procsVec.empty())
        {
            cerr << "ERROR: Failed to load workload from " << workloadPath << "\n";
            return 1;
        }
    }
    else
    {
        // Default tiny workload if none given
        Process p1(1, 0, 1);
        p1.bursts.push_back(Burst(true, 5));
        p1.bursts.push_back(Burst(false, 3));
        p1.bursts.push_back(Burst(true, 4));

        Process p2(2, 2, 2);
        p2.bursts.push_back(Burst(true, 3));
        p2.bursts.push_back(Burst(false, 2));
        p2.bursts.push_back(Burst(true, 2));

        Process p3(3, 4, 3);
        p3.bursts.push_back(Burst(true, 4));

        p1.tickets = 10;
        p2.tickets = 1;
        p3.tickets = 1;
        p1.deadline = 20;
        p2.deadline = 15;
        p3.deadline = 25;

        procsVec = {p1, p2, p3};
    }

    // ---- Ensure output dir exists ----
    system(("mkdir -p " + outdir).c_str());

    // ---- Run simulation ----
    Simulator sim;
    cout << "Running algo=" << algo << " procs=" << procs
         << " quantum=" << quantum << "\n";
    SimulatorResult r = sim.run(procsVec, policyMap[algo], quantum, false);

    // ---- Write summary CSV ----
    string outcsv = outdir + "/compare_results.csv";
    bool newFile = !ifstream(outcsv).good();
    ofstream csv(outcsv, ios::app);

    if (newFile)
    {
        csv << "policy,makespan,cpu_util,throughput,avg_turn,"
               "avg_wait,jain,deadline_misses,avg_lateness\n";
    }

    csv << algo << "," << r.makespan << "," << fixed << setprecision(4)
        << r.cpuUtilization << "," << r.throughput << ","
        << r.avgTurnaround << "," << r.avgWaiting << ","
        << r.jainFairness << "," << r.deadlineMisses << ","
        << r.avgLateness << "\n";
    csv.close();

    // ---- Write timeline ----
    string tfile = outdir + "/timeline_" + algo + ".csv";
    ofstream tf(tfile);
    tf << "time,pid\n";
    for (size_t i = 0; i < r.timeline.size(); ++i)
        tf << i << "," << r.timeline[i] << "\n";
    tf.close();

    cout << "Wrote results into " << outdir << "\n";
    return 0;
}
