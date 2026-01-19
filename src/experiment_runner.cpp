#include "../include/Simulator.hpp"
#include "../include/Process.hpp"
#include "../include/Burst.hpp"

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <filesystem>
#include <iomanip>

using namespace std;
namespace fs = std::filesystem;

// Generate a synthetic workload compatible with your Process struct.
// Each process will have 1..3 CPU bursts and IO bursts between them.
static vector<Process> generateWorkload(int n, int seed = 42, int maxArrival = 10)
{
    vector<Process> procs;
    mt19937 rng(seed);
    uniform_int_distribution<int> arrivalDist(0, maxArrival);
    uniform_int_distribution<int> cpuBurstCount(1, 3);
    uniform_int_distribution<int> cpuLen(1, 10);
    uniform_int_distribution<int> ioLen(1, 5);
    uniform_int_distribution<int> prioDist(1, 5);
    uniform_int_distribution<int> ticketDist(1, 20);
    uniform_int_distribution<int> slackDist(5, 20);

    for (int i = 0; i < n; ++i)
    {
        int pid = i + 1;
        int at = arrivalDist(rng);
        int pr = prioDist(rng);
        Process p(pid, at, pr);

        int cpus = cpuBurstCount(rng);
        for (int b = 0; b < cpus; ++b)
        {
            int c = cpuLen(rng);
            p.bursts.emplace_back(true, c); // CPU burst
            if (b < cpus - 1)
            {
                int io = ioLen(rng);
                p.bursts.emplace_back(false, io); // IO burst
            }
        }

        // set tickets (for Lottery/Stride)
        p.tickets = ticketDist(rng);
        // set a deadline: arrival + total cpu time + slack
        int totalCpu = 0;
        for (auto &B : p.bursts)
            if (B.isCpu)
                totalCpu += B.timeNeeded;
        p.deadline = p.arrivalTime + totalCpu + slackDist(rng);
        p.period = 0; // not used for now

        // initialize remainingBurstTime for simulator expectation
        p.remainingBurstTime = (p.bursts.empty() ? 0 : p.bursts[0].timeNeeded);

        procs.push_back(std::move(p));
    }
    return procs;
}

// Map Policy enum to human-friendly string (same names used in compare)
static std::string policyToString(Policy pol)
{
    switch (pol)
    {
    case Policy::FCFS:
        return "FCFS";
    case Policy::SJF:
        return "SJF";
    case Policy::SRTF:
        return "SRTF";
    case Policy::RR:
        return "RR";
    case Policy::PRIORITY:
        return "PRIORITY";
    case Policy::MLFQ:
        return "MLFQ";
    case Policy::LOTTERY:
        return "LOTTERY";
    case Policy::STRIDE:
        return "STRIDE";
    case Policy::EDF:
        return "EDF";
    case Policy::RMS:
        return "RMS";
    default:
        return "UNKNOWN";
    }
}

static void writeHeader(ofstream &out)
{
    out << "policy,parameter,makespan,cpu_util,throughput,avg_turn,avg_wait,jain,deadline_misses,avg_lateness\n";
}

static void writeResultRow(ofstream &out, const string &policyName, const string &paramName, const string &paramVal, const SimulatorResult &r)
{
    out << policyName << "," << paramName << "," << paramVal << ","
        << r.makespan << "," << fixed << setprecision(4) << r.cpuUtilization << "," << r.throughput << ","
        << r.avgTurnaround << "," << r.avgWaiting << "," << r.jainFairness << ","
        << r.deadlineMisses << "," << r.avgLateness << "\n";
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cerr << "Usage: ./experiment_runner [quantum_sweep|process_count_sweep]\n";
        return 1;
    }
    string mode = argv[1];

    // create output/experiments relative to build dir: ../output/experiments
    fs::path outdir = fs::path("..") / "output" / "experiments";
    try
    {
        fs::create_directories(outdir);
    }
    catch (const std::exception &e)
    {
        cerr << "Failed to create output directory: " << e.what() << "\n";
        return 1;
    }

    if (mode == "quantum_sweep")
    {
        fs::path outFile = outdir / "quantum_sweep.csv";
        ofstream out(outFile);
        if (!out)
        {
            cerr << "Failed to open " << outFile << "\n";
            return 1;
        }
        writeHeader(out);

        // use a fixed workload for fair comparison
        auto workload = generateWorkload(10, /*seed=*/123, /*maxArrival=*/5);

        vector<int> quanta = {1, 2, 4, 8, 16};
        for (int q : quanta)
        {
            Simulator sim;
            // run RR with different quantum
            SimulatorResult r = sim.run(workload, Policy::RR, q, false);
            writeResultRow(out, "RR", "quantum", to_string(q), r);
        }

        cout << "Wrote quantum sweep -> " << outFile << "\n";
        out.close();
        return 0;
    }
    else if (mode == "process_count_sweep")
    {
        fs::path outFile = outdir / "process_count_sweep.csv";
        ofstream out(outFile);
        if (!out)
        {
            cerr << "Failed to open " << outFile << "\n";
            return 1;
        }
        writeHeader(out);

        vector<int> counts = {5, 10, 20, 50};
        // run for a set of policies
        vector<Policy> pols = {Policy::FCFS, Policy::SJF, Policy::SRTF, Policy::RR, Policy::PRIORITY, Policy::MLFQ, Policy::LOTTERY, Policy::STRIDE, Policy::EDF, Policy::RMS};

        for (int n : counts)
        {
            auto workload = generateWorkload(n, /*seed=*/100 + n, /*maxArrival=*/10);
            for (Policy pol : pols)
            {
                Simulator sim;
                int quantum = 2;
                if (pol == Policy::RR)
                    quantum = 4; // default quantum for RR experiments
                SimulatorResult r = sim.run(workload, pol, quantum, false);
                writeResultRow(out, policyToString(pol), "proc_count", to_string(n), r);
            }
        }

        cout << "Wrote process count sweep -> " << outFile << "\n";
        out.close();
        return 0;
    }
    else
    {
        cerr << "Unknown mode '" << mode << "'. Supported: quantum_sweep, process_count_sweep\n";
        return 1;
    }
}
