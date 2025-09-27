#ifndef EVENT_H
#define EVENT_H

#include "customer.h"

// Forward declaration to avoid circular dependency
typedef struct Teller Teller;

// Global queue mode
extern int queueMode;  // Changed from QueueMode to int for simplicity

typedef enum { SINGLE_QUEUE, MULTI_QUEUE } QueueMode;
typedef enum { ARRIVAL, SERVICE_COMPLETE, TELLER_IDLE } EventType;

typedef struct Event {
    float time;
    EventType type;
    void (*action)(struct Event *);
    Customer *customer;
    Teller *teller;
    struct Event *next;
} Event;

typedef struct {
    Event *head;
} EventQueue;

// Function pointer logging
void logFunctionCall(const char* functionName, EventType type);

Event *createEvent(float time, EventType type, void (*action)(Event*), Customer *c, Teller *t);
void addEvent(EventQueue *eq, Event *e);
Event *popEvent(EventQueue *eq);
void freeEvent(Event *e);

#endif