#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "system_types.h"

/* Min-Heap Priority Queue structure for food items */
typedef struct {
    FoodItem* items;
    int size;
    int capacity;
} PriorityQueue;

/* Date comparison utility used for heap priority */
int compare_dates(Date d1, Date d2);

/* Priority Queue Operations */
PriorityQueue* create_pq(int capacity);
void insert_pq(PriorityQueue* pq, FoodItem item);
int extract_min_pq(PriorityQueue* pq, FoodItem* out_item);
int peek_min_pq(PriorityQueue* pq, FoodItem* out_item);
int is_pq_empty(PriorityQueue* pq);
void free_pq(PriorityQueue* pq);

#endif /* PRIORITY_QUEUE_H */
