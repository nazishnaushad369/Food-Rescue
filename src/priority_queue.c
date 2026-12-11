#include "../include/priority_queue.h"
#include <stdio.h>
#include <stdlib.h>

/* Date comparison logic */
int compare_dates(Date d1, Date d2) {
    if (d1.year != d2.year)
        return (d1.year < d2.year) ? -1 : 1;
    if (d1.month != d2.month)
        return (d1.month < d2.month) ? -1 : 1;
    if (d1.day != d2.day)
        return (d1.day < d2.day) ? -1 : 1;
    if (d1.hour != d2.hour)
        return (d1.hour < d2.hour) ? -1 : 1;
    if (d1.minute != d2.minute)
        return (d1.minute < d2.minute) ? -1 : 1;
    return 0;
}

/* Heap element swap */
static void swap_items(FoodItem* a, FoodItem* b) {
    FoodItem temp = *a;
    *a = *b;
    *b = temp;
}

/* Creates Priority Queue */
PriorityQueue* create_pq(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    if (pq == NULL) {
        perror("Failed to allocate Priority Queue");
        return NULL;
    }
    pq->items = (FoodItem*)malloc(capacity * sizeof(FoodItem));
    if (pq->items == NULL) {
        perror("Failed to allocate Priority Queue array");
        free(pq);
        return NULL;
    }
    pq->size = 0;
    pq->capacity = capacity;
    return pq;
}

/* Bubble Up */
static void heapify_up(PriorityQueue* pq, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (compare_dates(pq->items[idx].expiry, pq->items[parent].expiry) < 0) {
            swap_items(&pq->items[idx], &pq->items[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

/* Bubble Down */
static void heapify_down(PriorityQueue* pq, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < pq->size && compare_dates(pq->items[left].expiry, pq->items[smallest].expiry) < 0) {
        smallest = left;
    }
    if (right < pq->size && compare_dates(pq->items[right].expiry, pq->items[smallest].expiry) < 0) {
        smallest = right;
    }

    if (smallest != idx) {
        swap_items(&pq->items[idx], &pq->items[smallest]);
        heapify_down(pq, smallest);
    }
}

/* Insert element (Heapify Up) */
void insert_pq(PriorityQueue* pq, FoodItem item) {
    if (pq == NULL) return;
    if (pq->size >= pq->capacity) {
        pq->capacity *= 2;
        FoodItem* temp = (FoodItem*)realloc(pq->items, pq->capacity * sizeof(FoodItem));
        if (temp == NULL) {
            perror("Failed to resize Priority Queue");
            return;
        }
        pq->items = temp;
    }
    pq->items[pq->size] = item;
    pq->size++;
    heapify_up(pq, pq->size - 1);
}

/* Extract Min element (Heapify Down) */
int extract_min_pq(PriorityQueue* pq, FoodItem* out_item) {
    if (pq == NULL || pq->size == 0) return 0;
    if (out_item != NULL) {
        *out_item = pq->items[0];
    }
    pq->items[0] = pq->items[pq->size - 1];
    pq->size--;
    if (pq->size > 0) {
        heapify_down(pq, 0);
    }
    return 1;
}

/* Peek Min */
int peek_min_pq(PriorityQueue* pq, FoodItem* out_item) {
    if (pq == NULL || pq->size == 0) return 0;
    if (out_item != NULL) {
        *out_item = pq->items[0];
    }
    return 1;
}

/* Check if Empty */
int is_pq_empty(PriorityQueue* pq) {
    return (pq == NULL || pq->size == 0);
}

/* Free Heap */
void free_pq(PriorityQueue* pq) {
    if (pq == NULL) return;
    free(pq->items);
    free(pq);
}
