#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <vector>
#include <memory>
#include "Process.hpp"

enum class Policy
{
    FCFS,
    SJF,
    SRTF,
    RR,
    PRIORITY,
    MLFQ,
    LOTTERY,
    STRIDE,
    EDF,
    RMS
};

struct SimulatorResult
{
    double cpuUtilization;
    double throughput;
    double avgTurnaround;
    double avgWaiting;
    std::vector<int> timeline; // pid at each time unit (0 = idle)
    int makespan;

    // new metrics
    std::vector<int> perProcessCpu; // cpu time received per process index order
    double jainFairness;            // Jain's fairness index across CPU shares
    int deadlineMisses;             // number of missed deadlines (for processes with deadline>=0)
    double avgLateness;             // average (finish-deadline) for missed deadlines (or 0 if none)
};

class Simulator
{
public:
    Simulator() = default;
    // Run simulation with given processes and policy. quantum only used for RR/MLFQ.
    SimulatorResult run(std::vector<Process> processes, Policy policy, int quantum = 2, bool verbose = false);
};

#endif // SIMULATOR_H
