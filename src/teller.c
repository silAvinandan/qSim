#include <stdlib.h>
#include "../include/teller.h"

Teller *createTeller(int id) {
    Teller *t = (Teller *)malloc(sizeof(Teller));
    t->id = id;
    t->idleTime = 0;
    t->busyTime = 0;
    t->line = createQueue();
    return t;
}

void freeTeller(Teller *t) {
    freeQueue(t->line);
    free(t);
}