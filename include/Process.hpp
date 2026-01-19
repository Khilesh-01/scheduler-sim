#ifndef PROCESS_H
#define PROCESS_H

#include <vector>
#include <string>
#include "Burst.hpp"

struct Process
{
    int pid;
    int arrivalTime;
    int priority;
    std::vector<Burst> bursts;
    int currentBurstIndex = 0;
    int remainingBurstTime = 0;
    int finishTime = -1;
    int startTime = -1;
    double totalCpuTime = 0;
    double totalWaiting = 0;

    int deadline = -1;
    int period = 0;
    int tickets = 1;
    double stride = 0.0;
    double passValue = 0.0;

    Process(int pid = 0, int arrival = 0, int prio = 0) : pid(pid), arrivalTime(arrival), priority(prio) {}
    bool isFinished() const { return currentBurstIndex >= (int)bursts.size(); }
};

#endif // PROCESS_H
