#ifndef CUSTOMER_H
#define CUSTOMER_H

typedef struct Customer {
    int id;
    float arrivalTime;
    float serviceTime;
    float startServiceTime;
    float departureTime;
    struct Customer *next; // for queues
} Customer;

Customer *createCustomer(int id, float arrival, float service);
void freeCustomer(Customer *c);

#endif