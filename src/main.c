#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "../include/event.h"
#include "../include/customer.h"
#include "../include/teller.h"
#include "../include/queue.h"
#include "../include/stats.h"

/*
# Add queueMode definition after the other global variables in main.c
# Youll need to edit main.c manually and add:
# QueueMode queueMode;
# after the other global variable declarations
*/
/* Simulation parameters */
int numCustomers, numTellers;
float simTime, avgServiceTime;
//QueueMode queueMode;
int queueMode;

/* Global queues */
Queue *commonLine;  // For single queue mode
Teller **tellers;   // For multi queue mode

/* Global event queue */
EventQueue eq = { NULL };

/* Statistics */
SimulationStats stats;

/* Function prototypes */
void handleArrival(Event *e);
void handleServiceComplete(Event *e);
void handleTellerIdle(Event *e);
void runSimulation(QueueMode mode);
void logFunctionCall(const char* functionName, EventType type);

/* ================= Function Pointer Logging ================= */
void logFunctionCall(const char* functionName, EventType type) {
    const char* typeStr[] = {"ARRIVAL", "SERVICE_COMPLETE", "TELLER_IDLE"};
    printf("[FUNCTION_POINTER] %s called for event type: %s\n", functionName, typeStr[type]);
}

/* ================= Event Handlers ================= */
void handleArrival(Event *e) {
    logFunctionCall("handleArrival", e->type);
    
    Customer *c = e->customer;
    printf("[%.2f] Customer %d arrived\n", e->time, c->id);

    if (queueMode == SINGLE_QUEUE) {
        // Single queue mode - add to common line
        enqueue(commonLine, c);
        
        // Assign to first available teller
        for (int i = 0; i < numTellers; i++) {
            if (queueLength(commonLine) > 0 && queueLength(tellers[i]->line) == 0) {
                Customer *next = dequeue(commonLine);
                next->startServiceTime = e->time;
                float finishTime = e->time + next->serviceTime;
                Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, tellers[i]);
                addEvent(&eq, serviceEvent);
            }
        }
    } else {
        // Multi queue mode - add to shortest teller line
        Teller *shortestTeller = tellers[0];
        for (int i = 1; i < numTellers; i++) {
            if (queueLength(tellers[i]->line) < queueLength(shortestTeller->line)) {
                shortestTeller = tellers[i];
            }
        }
        enqueue(shortestTeller->line, c);
        
        // If teller is free, start service immediately
        if (queueLength(shortestTeller->line) == 1) {
            Customer *next = dequeue(shortestTeller->line);
            next->startServiceTime = e->time;
            float finishTime = e->time + next->serviceTime;
            Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, shortestTeller);
            addEvent(&eq, serviceEvent);
        }
    }
}

void handleServiceComplete(Event *e) {
    logFunctionCall("handleServiceComplete", e->type);
    
    Customer *c = e->customer;
    Teller *t = e->teller;
    
    c->departureTime = e->time;
    float waitTime = c->startServiceTime - c->arrivalTime;
    float timeInBank = c->departureTime - c->arrivalTime;

    // Record statistics
    recordCustomerStats(&stats, waitTime, c->serviceTime);
    recordTellerStats(&stats, c->serviceTime, 0);

    printf("[%.2f] Customer %d finished (Wait: %.2f, Total: %.2f)\n",
           e->time, c->id, waitTime, timeInBank);

    freeCustomer(c);

    // Handle next customer based on queue mode
    if (queueMode == SINGLE_QUEUE) {
        if (queueLength(commonLine) > 0) {
            Customer *next = dequeue(commonLine);
            next->startServiceTime = e->time;
            float finishTime = e->time + next->serviceTime;
            Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, t);
            addEvent(&eq, serviceEvent);
        } else {
            // Teller goes idle
            float idleDelay = (rand() % 150) + 1;
            Event *idleEvent = createEvent(e->time + idleDelay, TELLER_IDLE, handleTellerIdle, NULL, t);
            addEvent(&eq, idleEvent);
        }
    } else {
        // Multi queue mode - check this teller's line first, then others
        if (queueLength(t->line) > 0) {
            Customer *next = dequeue(t->line);
            next->startServiceTime = e->time;
            float finishTime = e->time + next->serviceTime;
            Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, t);
            addEvent(&eq, serviceEvent);
        } else {
            // Check other tellers' lines
            int found = 0;
            for (int i = 0; i < numTellers && !found; i++) {
                if (queueLength(tellers[i]->line) > 0) {
                    Customer *next = dequeue(tellers[i]->line);
                    next->startServiceTime = e->time;
                    float finishTime = e->time + next->serviceTime;
                    Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, t);
                    addEvent(&eq, serviceEvent);
                    found = 1;
                }
            }
            if (!found) {
                // All lines empty - teller goes idle
                float idleDelay = (rand() % 150) + 1;
                Event *idleEvent = createEvent(e->time + idleDelay, TELLER_IDLE, handleTellerIdle, NULL, t);
                addEvent(&eq, idleEvent);
            }
        }
    }
}

void handleTellerIdle(Event *e) {
    logFunctionCall("handleTellerIdle", e->type);
    
    Teller *t = e->teller;
    float idleTime = (rand() % 150 + 1) / 60.0f; // Convert to minutes
    recordTellerStats(&stats, 0, idleTime);

    if (queueMode == SINGLE_QUEUE) {
        if (queueLength(commonLine) > 0) {
            Customer *next = dequeue(commonLine);
            next->startServiceTime = e->time;
            float finishTime = e->time + next->serviceTime;
            Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, t);
            addEvent(&eq, serviceEvent);
        } else {
            float idleDelay = (rand() % 150) + 1;
            Event *idleEvent = createEvent(e->time + idleDelay, TELLER_IDLE, handleTellerIdle, NULL, t);
            addEvent(&eq, idleEvent);
        }
    } else {
        // Multi queue mode
        int found = 0;
        for (int i = 0; i < numTellers && !found; i++) {
            if (queueLength(tellers[i]->line) > 0) {
                Customer *next = dequeue(tellers[i]->line);
                next->startServiceTime = e->time;
                float finishTime = e->time + next->serviceTime;
                Event *serviceEvent = createEvent(finishTime, SERVICE_COMPLETE, handleServiceComplete, next, t);
                addEvent(&eq, serviceEvent);
                found = 1;
            }
        }
        if (!found) {
            float idleDelay = (rand() % 150) + 1;
            Event *idleEvent = createEvent(e->time + idleDelay, TELLER_IDLE, handleTellerIdle, NULL, t);
            addEvent(&eq, idleEvent);
        }
    }
}

/* ================= Simulation Runner ================= */
void runSimulation(QueueMode mode) {
    queueMode = mode;
    initStats(&stats, numCustomers);
    
    // Create event queue
    eq.head = NULL;
    
    // Create queues based on mode
    if (mode == SINGLE_QUEUE) {
        commonLine = createQueue();
    }
    
    // Create tellers
    tellers = (Teller **)malloc(numTellers * sizeof(Teller *));
    for (int i = 0; i < numTellers; i++) {
        tellers[i] = createTeller(i+1);
    }

    // Generate customer arrivals
    for (int i = 0; i < numCustomers; i++) {
        float arrTime = simTime * rand() / (float)RAND_MAX;
        float serviceTime = 2 * avgServiceTime * rand() / (float)RAND_MAX;
        Customer *c = createCustomer(i+1, arrTime, serviceTime);
        Event *arrivalEvent = createEvent(arrTime, ARRIVAL, handleArrival, c, NULL);
        addEvent(&eq, arrivalEvent);
    }

    // Simulation loop
    Event *curr;
    while ((curr = popEvent(&eq)) != NULL) {
        curr->action(curr);
        freeEvent(curr);
    }

    // Print results
    printf("\n=== %s QUEUE SIMULATION ===\n", 
           mode == SINGLE_QUEUE ? "SINGLE" : "MULTIPLE");
    printStats(&stats, mode == SINGLE_QUEUE ? "Single" : "Multiple", numTellers);

    // Cleanup
    for (int i = 0; i < numTellers; i++) {
        freeTeller(tellers[i]);
    }
    free(tellers);
    
    if (mode == SINGLE_QUEUE) {
        freeQueue(commonLine);
    }
    
    freeStats(&stats);
}

/* ================= MAIN ================= */
int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s #customers #tellers simTime avgServiceTime\n", argv[0]);
        return 1;
    }

    numCustomers = atoi(argv[1]);
    numTellers = atoi(argv[2]);
    simTime = atof(argv[3]);
    avgServiceTime = atof(argv[4]);

    srand(time(NULL));

    printf("Bank Simulation: %d customers, %d tellers, %.1f minutes, avg service: %.1f\n\n",
           numCustomers, numTellers, simTime, avgServiceTime);

    // Run both simulations
    runSimulation(SINGLE_QUEUE);
    runSimulation(MULTI_QUEUE);

    return 0;
}