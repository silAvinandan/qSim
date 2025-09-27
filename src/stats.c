#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/stats.h"

void initStats(SimulationStats *stats, int maxCustomers) {
    stats->totalCustomers = 0;
    stats->totalWaitTime = 0;
    stats->maxWaitTime = 0;
    stats->totalServiceTime = 0;
    stats->totalIdleTime = 0;
    stats->waitTimes = (float *)malloc(maxCustomers * sizeof(float));
}

void recordCustomerStats(SimulationStats *stats, float waitTime, float serviceTime) {
    stats->totalCustomers++;
    stats->totalWaitTime += waitTime;
    stats->totalServiceTime += serviceTime;
    if (stats->totalCustomers > 0) {
        stats->waitTimes[stats->totalCustomers - 1] = waitTime;
    }
    if (waitTime > stats->maxWaitTime) {
        stats->maxWaitTime = waitTime;
    }
}

void recordTellerStats(SimulationStats *stats, float serviceTime, float idleTime) {
    stats->totalServiceTime += serviceTime;
    stats->totalIdleTime += idleTime;
}

void printStats(SimulationStats *stats, const char* queueType, int numTellers) {
    float avgWait = stats->totalCustomers > 0 ? stats->totalWaitTime / stats->totalCustomers : 0;
    
    // Calculate standard deviation
    float variance = 0;
    for (int i = 0; i < stats->totalCustomers; i++) {
        float diff = stats->waitTimes[i] - avgWait;
        variance += diff * diff;
    }
    float stdDev = stats->totalCustomers > 0 ? sqrt(variance / stats->totalCustomers) : 0;

    printf("Total customers served: %d\n", stats->totalCustomers);
    printf("Number of tellers: %d\n", numTellers);
    printf("Queue type: %s\n", queueType);
    printf("Average wait time: %.2f minutes\n", avgWait);
    printf("Standard deviation: %.2f minutes\n", stdDev);
    printf("Maximum wait time: %.2f minutes\n", stats->maxWaitTime);
    printf("Total service time: %.2f minutes\n", stats->totalServiceTime);
    printf("Total idle time: %.2f minutes\n", stats->totalIdleTime);
    printf("Teller utilization: %.1f%%\n\n", 
           stats->totalServiceTime / (stats->totalServiceTime + stats->totalIdleTime) * 100);
}

void freeStats(SimulationStats *stats) {
    free(stats->waitTimes);
}