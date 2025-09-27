#include <stdlib.h>
#include "../include/event.h"

Event *createEvent(float time, EventType type, void (*action)(Event*), Customer *c, Teller *t) {
    Event *e = (Event *)malloc(sizeof(Event));
    e->time = time;
    e->type = type;
    e->action = action;
    e->customer = c;
    e->teller = t;
    e->next = NULL;
    return e;
}

void addEvent(EventQueue *eq, Event *e) {
    if (!eq->head || e->time < eq->head->time) {
        e->next = eq->head;
        eq->head = e;
        return;
    }
    Event *curr = eq->head;
    while (curr->next && curr->next->time <= e->time) curr = curr->next;
    e->next = curr->next;
    curr->next = e;
}

Event *popEvent(EventQueue *eq) {
    if (!eq->head) return NULL;
    Event *e = eq->head;
    eq->head = eq->head->next;
    e->next = NULL;
    return e;
}

void freeEvent(Event *e) {
    free(e);
}
