#ifndef FOOD_H
#define FOOD_H

#include "system_types.h"
#include "queue.h"
#include "stack.h"
#include "priority_queue.h"
#include "hashmap.h"

/* Sorting options */
#define SORT_BY_EXPIRY 1
#define SORT_BY_QUANTITY 2
#define SORT_BY_DONOR_NAME 3

/* Sorting & Searching signatures */
void merge_sort_food(FoodItem* items, int l, int r, int sort_by_option, DonorHashMap* donor_hash);
int binary_search_food(FoodItem* items, int count, const char* target_id, int* steps);

/* Allocation Matching Engine */
void allocate_food(
    RequestQueue* req_queue,
    PriorityQueue* food_pq,
    TransactionStack* tx_stack,
    FoodItem* food_items,
    int* food_count,
    DonorHashMap* donor_hash,
    NGOHashMap* ngo_hash
);

#endif /* FOOD_H */
