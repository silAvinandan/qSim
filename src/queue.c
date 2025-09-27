#include <stdlib.h>
#include "../include/queue.h"

Queue *createQueue() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    q->length = 0;
    return q;
}

void enqueue(Queue *q, Customer *c) {
    c->next = NULL;
    if (q->rear) q->rear->next = c;
    else q->front = c;
    q->rear = c;
    q->length++;
}

Customer *dequeue(Queue *q) {
    if (!q->front) return NULL;
    Customer *c = q->front;
    q->front = c->next;
    if (!q->front) q->rear = NULL;
    q->length--;
    return c;
}

int queueLength(Queue *q) {
    return q->length;
}

void freeQueue(Queue *q) {
    Customer *c;
    while ((c = dequeue(q)) != NULL) freeCustomer(c);
    free(q);
}