#include <stdlib.h>
#include "../include/customer.h"

Customer *createCustomer(int id, float arrival, float service) {
    Customer *c = (Customer *)malloc(sizeof(Customer));
    c->id = id;
    c->arrivalTime = arrival;
    c->serviceTime = service;
    c->startServiceTime = 0;
    c->departureTime = 0;
    c->next = NULL;
    return c;
}

void freeCustomer(Customer *c) {
    free(c);
}