#ifndef QUEUE_H
#define QUEUE_H

#include "customer.h"

typedef struct Queue {
    Customer *front;
    Customer *rear;
    int length;
} Queue;

Queue *createQueue();
void enqueue(Queue *q, Customer *c);
Customer *dequeue(Queue *q);
int queueLength(Queue *q);
void freeQueue(Queue *q);

#endif