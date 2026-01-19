#ifndef BURST_H
#define BURST_H

struct Burst {
    bool isCpu; // true = CPU burst, false = IO burst
    int timeNeeded;
    Burst(bool isCpu=true, int t=0): isCpu(isCpu), timeNeeded(t) {}
};

#endif // BURST_H
