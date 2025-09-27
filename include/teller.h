#ifndef TELLER_H
#define TELLER_H

#include "queue.h"

typedef struct Teller {
    int id;
    float idleTime;
    float busyTime;
    Queue *line;  // For multi-queue mode
} Teller;

Teller *createTeller(int id);
void freeTeller(Teller *t);

#endif