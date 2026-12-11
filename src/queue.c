#include "../include/queue.h"
#include <stdio.h>
#include <stdlib.h>

/* Creates a new empty request queue */
RequestQueue* create_queue() {
    RequestQueue* q = (RequestQueue*)malloc(sizeof(RequestQueue));
    if (q == NULL) {
        perror("Failed to allocate memory for Request Queue");
        return NULL;
    }
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

/* Enqueues a new food request to the back of the queue */
void enqueue(RequestQueue* q, DonationRequest req) {
    if (q == NULL) return;
    
    RequestNode* new_node = (RequestNode*)malloc(sizeof(RequestNode));
    if (new_node == NULL) {
        perror("Failed to allocate memory for Request Node");
        return;
    }
    new_node->data = req;
    new_node->next = NULL;
    
    if (q->rear == NULL) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
    q->size++;
}

/* Dequeues the front food request. Returns 1 if successful, 0 if queue is empty */
int dequeue(RequestQueue* q, DonationRequest* out_req) {
    if (q == NULL || q->front == NULL) {
        return 0;
    }
    
    RequestNode* temp = q->front;
    if (out_req != NULL) {
        *out_req = temp->data;
    }
    
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    q->size--;
    return 1;
}

/* Checks if the request queue is empty. Returns 1 if empty, 0 otherwise */
int is_queue_empty(RequestQueue* q) {
    return (q == NULL || q->front == NULL);
}

/* Frees the request queue and all remaining nodes */
void free_queue(RequestQueue* q) {
    if (q == NULL) return;
    
    RequestNode* current = q->front;
    while (current != NULL) {
        RequestNode* temp = current;
        current = current->next;
        free(temp);
    }
    free(q);
}
