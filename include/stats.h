#ifndef STATS_H
#define STATS_H

typedef struct {
    int totalCustomers;
    float totalWaitTime;
    float maxWaitTime;
    float totalServiceTime;
    float totalIdleTime;
    float *waitTimes; // For standard deviation
} SimulationStats;

void initStats(SimulationStats *stats, int maxCustomers);
void recordCustomerStats(SimulationStats *stats, float waitTime, float serviceTime);
void recordTellerStats(SimulationStats *stats, float serviceTime, float idleTime);
void printStats(SimulationStats *stats, const char* queueType, int numTellers);
void freeStats(SimulationStats *stats);

#endif