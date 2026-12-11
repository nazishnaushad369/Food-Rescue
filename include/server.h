#ifndef SERVER_H
#define SERVER_H

#include "system_types.h"
#include "donor.h"
#include "ngo.h"
#include "food.h"
#include "queue.h"
#include "stack.h"
#include "bst.h"
#include "graph.h"
#include "hashmap.h"
#include "priority_queue.h"

/* Starts the embedded HTTP Winsock REST API Server on Port 8080 */
void start_http_server(
    DonorNode** donor_head, DonorHashMap* donor_hash,
    NGONode** ngo_head, NGOHashMap* ngo_hash,
    FoodItem** food_items, int* food_count, PriorityQueue* food_pq,
    RequestQueue* req_queue, TransactionStack* tx_stack,
    BSTNode** bst_root, Graph* route_graph
);

#endif /* SERVER_H */
