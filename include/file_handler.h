#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "system_types.h"
#include "donor.h"
#include "ngo.h"
#include "hashmap.h"
#include "queue.h"
#include "priority_queue.h"
#include "stack.h"

/* Paths for flat database text files */
#define DONOR_FILE "data/donors.txt"
#define NGO_FILE "data/ngos.txt"
#define FOOD_FILE "data/food.txt"
#define REQUEST_FILE "data/requests.txt"
#define TRANSACTION_FILE "data/transactions.txt"

/* Directory helper */
void ensure_data_directory();

/* Serialization & Load functions */
int save_donors(DonorNode* head);
int load_donors(DonorNode** head, DonorHashMap* map);

int save_ngos(NGONode* head);
int load_ngos(NGONode** head, NGOHashMap* map);

int save_food(FoodItem* items, int count);
int load_food(FoodItem** out_items, int* out_count, PriorityQueue* pq);

int save_requests(RequestQueue* q);
int load_requests(RequestQueue* q);

int save_transactions(TransactionStack* s);
int load_transactions(TransactionStack* s);

#endif /* FILE_HANDLER_H */
