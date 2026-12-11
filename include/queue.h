#ifndef QUEUE_H
#define QUEUE_H

#include "system_types.h"

/* Node representing an item in the request queue */
typedef struct RequestNode {
    DonationRequest data;
    struct RequestNode* next;
} RequestNode;

/* FIFO Queue structure with front and rear pointers */
typedef struct {
    RequestNode* front;
    RequestNode* rear;
    int size;
} RequestQueue;

/* Queue operations */
RequestQueue* create_queue();
void enqueue(RequestQueue* q, DonationRequest req);
int dequeue(RequestQueue* q, DonationRequest* out_req);
int is_queue_empty(RequestQueue* q);
void free_queue(RequestQueue* q);

#endif /* QUEUE_H */
