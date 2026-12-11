#include "../include/system_types.h"
#include "../include/donor.h"
#include "../include/ngo.h"
#include "../include/food.h"
#include "../include/queue.h"
#include "../include/stack.h"
#include "../include/bst.h"
#include "../include/graph.h"
#include "../include/hashmap.h"
#include "../include/priority_queue.h"
#include "../include/file_handler.h"
#include "../include/server.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Startup data seeder - Seeds 10 Donors, 8 NGOs, 15 Food Items, 10 Requests, 15 Transactions */
static void seed_mock_data(
    DonorNode** donor_head, DonorHashMap* donor_hash,
    NGONode** ngo_head, NGOHashMap* ngo_hash,
    FoodItem** food_items, int* food_count, PriorityQueue* pq,
    RequestQueue* req_queue, TransactionStack* tx_stack
) {
    // 1. Seed 10 Donors with realistic Indian establishments (username/password added)
    Donor d1 = {"D101", "Bengaluru Club Restaurant", "+919845012345", "MG Road, Bengaluru", "donor1", "donor1"};
    Donor d2 = {"D102", "Hosur Highway Dhaba", "+919443298765", "Sipcot Phase 2, Hosur", "donor2", "donor2"};
    Donor d3 = {"D103", "Chennai Central Caterers", "+919884011223", "Poonamallee High Road, Chennai", "donor3", "donor3"};
    Donor d4 = {"D104", "Krishnagiri Mango Farms", "+919486512345", "National Highway 44, Krishnagiri", "donor4", "donor4"};
    Donor d5 = {"D105", "Electronic City Tech Cafeteria", "+919900012345", "Phase 1, Electronic City, Bengaluru", "donor5", "donor5"};
    Donor d6 = {"D106", "Whitefield Bakeries Ltd", "+919740054321", "ITPL Main Road, Whitefield", "donor6", "donor6"};
    Donor d7 = {"D107", "Malur Farmers Cooperative", "+919448098765", "Industrial Area, Malur", "donor7", "donor7"};
    Donor d8 = {"D108", "Palace Gardens Banquet Hall", "+919844055667", "Sankey Road, Bengaluru", "donor8", "donor8"};
    Donor d9 = {"D109", "Anand Sweets & Savouries", "+919980077889", "Commercial Street, Bengaluru", "donor9", "donor9"};
    Donor d10 = {"D110", "Saravana Bhavan Express", "+919840011224", "T-Nagar, Chennai", "donor10", "donor10"};

    insert_donor(donor_head, d1); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d2); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d3); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d4); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d5); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d6); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d7); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d8); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d9); insert_donor_hashmap(donor_hash, *donor_head);
    insert_donor(donor_head, d10); insert_donor_hashmap(donor_hash, *donor_head);

    // 2. Seed 8 NGOs
    NGO n1 = {"R101", "Care & Share Shelter", "+917654321098", "Slum Board Block 4, Hosur", "ngo1", "ngo1"};
    NGO n2 = {"R102", "Hope Orphanage Home", "+916543210987", "Green Fields Enclave, Bengaluru", "ngo2", "ngo2"};
    NGO n3 = {"R103", "Red Cross Food Bank", "+916785431290", "Civil Hospital Road, Krishnagiri", "ngo3", "ngo3"};
    NGO n4 = {"R104", "Akshaya Patra Foundation", "+918025123456", "Rajajinagar, Bengaluru", "ngo4", "ngo4"};
    NGO n5 = {"R105", "Feed the Needy Chennai", "+919841098765", "Velachery, Chennai", "ngo5", "ngo5"};
    NGO n6 = {"R106", "Whitefield Welfare Society", "+919901122334", "Inner Circle, Whitefield", "ngo6", "ngo6"};
    NGO n7 = {"R107", "Malur Child Welfare Shelter", "+919449012345", "Gandhi Nagar, Malur", "ngo7", "ngo7"};
    NGO n8 = {"R108", "Hosur Community Kitchen", "+919443212345", "Denkanikottai Road, Hosur", "ngo8", "ngo8"};

    insert_ngo(ngo_head, n1); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n2); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n3); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n4); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n5); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n6); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n7); insert_ngo_hashmap(ngo_hash, *ngo_head);
    insert_ngo(ngo_head, n8); insert_ngo_hashmap(ngo_hash, *ngo_head);

    // 3. Seed 15 Food Items (surplus)
    FoodItem f1 = {"F101", "D101", "Steamed Basmati Rice", "Cooked", 30.0, {2026, 8, 20, 14, 0}, "AVAILABLE"};
    FoodItem f2 = {"F102", "D102", "Mixed Lentils Curry", "Cooked", 20.0, {2026, 8, 20, 16, 30}, "AVAILABLE"};
    FoodItem f3 = {"F103", "D103", "Fresh Apple Crates", "Perishable", 45.0, {2026, 8, 25, 10, 0}, "AVAILABLE"};
    FoodItem f4 = {"F104", "D104", "Fresh Mango Crates", "Perishable", 60.0, {2026, 8, 24, 9, 0}, "AVAILABLE"};
    FoodItem f5 = {"F105", "D105", "Chapati & Veg Curry", "Cooked", 50.0, {2026, 8, 20, 15, 0}, "AVAILABLE"};
    FoodItem f6 = {"F106", "D106", "Whole Wheat Bread", "Perishable", 25.0, {2026, 8, 22, 10, 0}, "AVAILABLE"};
    FoodItem f7 = {"F107", "D107", "Organic Tomatoes", "Perishable", 40.0, {2026, 8, 23, 11, 0}, "AVAILABLE"};
    FoodItem f8 = {"F108", "D108", "Assorted Dry Rations", "Dry Goods", 100.0, {2026, 8, 31, 10, 0}, "AVAILABLE"};
    FoodItem f9 = {"F109", "D109", "Premium Milk Cartons", "Perishable", 35.0, {2026, 8, 21, 8, 0}, "AVAILABLE"};
    FoodItem f10 = {"F110", "D110", "Vegetable Pulav", "Cooked", 40.0, {2026, 8, 20, 18, 0}, "AVAILABLE"};
    FoodItem f11 = {"F111", "D101", "Dry Wheat Flour Bags", "Dry Goods", 150.0, {2026, 9, 15, 10, 0}, "AVAILABLE"};
    FoodItem f12 = {"F112", "D102", "Sambar Rice Portions", "Cooked", 35.0, {2026, 8, 20, 17, 0}, "AVAILABLE"};
    FoodItem f13 = {"F113", "D105", "Fruit Salad Bowls", "Perishable", 15.0, {2026, 8, 20, 20, 0}, "AVAILABLE"};
    FoodItem f14 = {"F114", "D106", "Muffins & Cakes", "Perishable", 18.0, {2026, 8, 22, 15, 0}, "AVAILABLE"};
    FoodItem f15 = {"F115", "D108", "Dry Rice Bags", "Dry Goods", 200.0, {2026, 9, 30, 10, 0}, "AVAILABLE"};

    *food_count = 15;
    *food_items = malloc((*food_count) * sizeof(FoodItem));
    (*food_items)[0] = f1;  (*food_items)[1] = f2;  (*food_items)[2] = f3;
    (*food_items)[3] = f4;  (*food_items)[4] = f5;  (*food_items)[5] = f6;
    (*food_items)[6] = f7;  (*food_items)[7] = f8;  (*food_items)[8] = f9;
    (*food_items)[9] = f10; (*food_items)[10] = f11;(*food_items)[11] = f12;
    (*food_items)[12] = f13;(*food_items)[13] = f14;(*food_items)[14] = f15;

    for (int i = 0; i < 15; i++) {
        insert_pq(pq, (*food_items)[i]);
    }

    // 4. Seed 10 Pending Requests
    DonationRequest r1 = {"REQ101", "R101", "Cooked", 25.0, {2026, 8, 20, 10, 0}};
    DonationRequest r2 = {"REQ102", "R102", "Perishable", 15.0, {2026, 8, 20, 10, 10}};
    DonationRequest r3 = {"REQ103", "R103", "Any", 50.0, {2026, 8, 20, 10, 20}};
    DonationRequest r4 = {"REQ104", "R104", "Cooked", 40.0, {2026, 8, 20, 10, 30}};
    DonationRequest r5 = {"REQ105", "R105", "Perishable", 30.0, {2026, 8, 20, 10, 40}};
    DonationRequest r6 = {"REQ106", "R106", "Dry Goods", 80.0, {2026, 8, 20, 10, 50}};
    DonationRequest r7 = {"REQ107", "R107", "Any", 20.0, {2026, 8, 20, 11, 0}};
    DonationRequest r8 = {"REQ108", "R108", "Cooked", 30.0, {2026, 8, 20, 11, 10}};
    DonationRequest r9 = {"REQ109", "R101", "Perishable", 10.0, {2026, 8, 20, 11, 20}};
    DonationRequest r10 = {"REQ110", "R102", "Dry Goods", 60.0, {2026, 8, 20, 11, 30}};

    enqueue(req_queue, r1); enqueue(req_queue, r2); enqueue(req_queue, r3);
    enqueue(req_queue, r4); enqueue(req_queue, r5); enqueue(req_queue, r6);
    enqueue(req_queue, r7); enqueue(req_queue, r8); enqueue(req_queue, r9);
    enqueue(req_queue, r10);

    // 5. Seed 15 Transaction history records (Stack ledger)
    Transaction t1 = {"TX101", "F101", "D101", "R101", 10.0, {2026, 8, 20, 9, 0}};
    Transaction t2 = {"TX102", "F102", "D102", "R102", 5.0, {2026, 8, 20, 9, 5}};
    Transaction t3 = {"TX103", "F103", "D103", "R103", 20.0, {2026, 8, 20, 9, 10}};
    Transaction t4 = {"TX104", "F104", "D104", "R104", 15.0, {2026, 8, 20, 9, 15}};
    Transaction t5 = {"TX105", "F105", "D105", "R105", 25.0, {2026, 8, 20, 9, 20}};
    Transaction t6 = {"TX106", "F106", "D106", "R106", 12.0, {2026, 8, 20, 9, 25}};
    Transaction t7 = {"TX107", "F107", "D107", "R107", 8.0, {2026, 8, 20, 9, 30}};
    Transaction t8 = {"TX108", "F108", "D108", "R108", 40.0, {2026, 8, 20, 9, 35}};
    Transaction t9 = {"TX109", "F109", "D109", "R101", 15.0, {2026, 8, 20, 9, 40}};
    Transaction t10 = {"TX110", "F110", "D110", "R102", 20.0, {2026, 8, 20, 9, 45}};
    Transaction t11 = {"TX111", "F111", "D101", "R103", 50.0, {2026, 8, 20, 9, 50}};
    Transaction t12 = {"TX112", "F112", "D102", "R104", 15.0, {2026, 8, 20, 9, 55}};
    Transaction t13 = {"TX113", "F113", "D105", "R105", 10.0, {2026, 8, 20, 10, 0}};
    Transaction t14 = {"TX114", "F114", "D106", "R106", 5.0, {2026, 8, 20, 10, 5}};
    Transaction t15 = {"TX115", "F115", "D108", "R107", 100.0, {2026, 8, 20, 10, 10}};

    push_stack(tx_stack, t1);  push_stack(tx_stack, t2);  push_stack(tx_stack, t3);
    push_stack(tx_stack, t4);  push_stack(tx_stack, t5);  push_stack(tx_stack, t6);
    push_stack(tx_stack, t7);  push_stack(tx_stack, t8);  push_stack(tx_stack, t9);
    push_stack(tx_stack, t10); push_stack(tx_stack, t11); push_stack(tx_stack, t12);
    push_stack(tx_stack, t13); push_stack(tx_stack, t14); push_stack(tx_stack, t15);

    // Save persistent flat file databases
    save_donors(*donor_head);
    save_ngos(*ngo_head);
    save_food(*food_items, *food_count);
    save_requests(req_queue);
    save_transactions(tx_stack);
}

int main() {
    // Initialize Structures
    DonorNode* donor_list = NULL;
    DonorHashMap* donor_hash = create_donor_hashmap();

    NGONode* ngo_list = NULL;
    NGOHashMap* ngo_hash = create_ngo_hashmap();

    FoodItem* food_items = NULL;
    int food_count = 0;
    PriorityQueue* food_pq = create_pq(50);

    RequestQueue* req_queue = create_queue();
    TransactionStack* tx_stack = create_stack();

    ensure_data_directory();
    load_donors(&donor_list, donor_hash);
    load_ngos(&ngo_list, ngo_hash);
    load_food(&food_items, &food_count, food_pq);
    load_requests(req_queue);
    load_transactions(tx_stack);

    // Auto-seed mock data if database is empty on first boot
    if (donor_list == NULL && ngo_list == NULL && food_count == 0) {
        printf("[*] Database is empty. Seeding startup default records...\n");
        seed_mock_data(&donor_list, donor_hash, &ngo_list, ngo_hash, &food_items, &food_count, food_pq, req_queue, tx_stack);
    }

    // Build the BST Inventory representing active AVAILABLE items
    BSTNode* bst_root = NULL;
    for (int i = 0; i < food_count; i++) {
        if (strcmp(food_items[i].status, "AVAILABLE") == 0) {
            bst_root = insert_bst(bst_root, food_items[i]);
        }
    }

    // Initialize routing Graph
    Graph* route_graph = create_graph();
    add_vertex(route_graph, "H101", "Central Hub", "HUB");
    add_vertex(route_graph, "D101", "Bengaluru Club Restaurant", "DONOR");
    add_vertex(route_graph, "D102", "Hosur Highway Dhaba", "DONOR");
    add_vertex(route_graph, "D103", "Chennai Central Caterers", "DONOR");
    add_vertex(route_graph, "D104", "Krishnagiri Mango Farms", "DONOR");
    add_vertex(route_graph, "D105", "Electronic City Tech Cafeteria", "DONOR");
    add_vertex(route_graph, "R101", "Care & Share Shelter", "NGO");
    add_vertex(route_graph, "R102", "Hope Orphanage Home", "NGO");
    add_vertex(route_graph, "R103", "Red Cross Food Bank", "NGO");
    add_vertex(route_graph, "R104", "Akshaya Patra Foundation", "NGO");
    add_vertex(route_graph, "R105", "Feed the Needy Chennai", "NGO");

    add_edge(route_graph, "H101", "D101", 12.5);
    add_edge(route_graph, "H101", "D102", 35.0);
    add_edge(route_graph, "H101", "D105", 15.2);
    add_edge(route_graph, "H101", "R101", 38.0);
    add_edge(route_graph, "H101", "R102", 8.4);
    add_edge(route_graph, "H101", "R104", 10.0);

    add_edge(route_graph, "D101", "R102", 5.2);
    add_edge(route_graph, "D102", "R101", 4.5);
    add_edge(route_graph, "D102", "R103", 25.0);
    add_edge(route_graph, "D103", "R105", 6.8);
    add_edge(route_graph, "D104", "R103", 8.2);
    add_edge(route_graph, "D105", "R101", 20.5);

    // Auto-launch Web Dashboard in default browser
    printf("[*] Launching Web Dashboard...\n");
    #ifdef _WIN32
    system("start frontend\\index.html");
    #else
    system("open frontend/index.html");
    #endif

    // Start Socket HTTP REST Server
    start_http_server(
        &donor_list, donor_hash,
        &ngo_list, ngo_hash,
        &food_items, &food_count, food_pq,
        req_queue, tx_stack,
        &bst_root, route_graph
    );

    // Clean up
    free_donor_list(donor_list);
    free_donor_hashmap(donor_hash);
    free_ngo_list(ngo_list);
    free_ngo_hashmap(ngo_hash);
    free(food_items);
    free_pq(food_pq);
    free_queue(req_queue);
    free_stack(tx_stack);
    free_bst(bst_root);
    free(route_graph);

    return 0;
}
