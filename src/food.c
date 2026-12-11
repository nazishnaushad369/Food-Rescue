#include "../include/food.h"
#include "../include/file_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Date comparison helper (returns -1 if d1 < d2, 1 if d1 > d2, 0 if equal) */
int compare_dates_food(Date d1, Date d2) {
    if (d1.year != d2.year) return d1.year - d2.year;
    if (d1.month != d2.month) return d1.month - d2.month;
    if (d1.day != d2.day) return d1.day - d2.day;
    if (d1.hour != d2.hour) return d1.hour - d2.hour;
    return d1.minute - d2.minute;
}

/* Compare two food items by different sorting options */
static int compare_food_items(FoodItem f1, FoodItem f2, int option, DonorHashMap* donor_hash) {
    if (option == SORT_BY_QUANTITY) {
        return (f1.quantity > f2.quantity) ? 1 : ((f1.quantity < f2.quantity) ? -1 : 0);
    } else if (option == SORT_BY_DONOR_NAME) {
        char name1[100] = "", name2[100] = "";
        DonorNode* d1 = search_donor_hashmap(donor_hash, f1.donor_id);
        DonorNode* d2 = search_donor_hashmap(donor_hash, f2.donor_id);
        if (d1) strcpy(name1, d1->data.name);
        if (d2) strcpy(name2, d2->data.name);
        return strcmp(name1, name2);
    } else { // SORT_BY_EXPIRY
        return compare_dates_food(f1.expiry, f2.expiry);
    }
}

/* Merge Sort helper merge function */
static void merge_food(FoodItem* arr, int l, int m, int r, int option, DonorHashMap* donor_hash) {
    int n1 = m - l + 1;
    int n2 = r - m;

    FoodItem* L = (FoodItem*)malloc(n1 * sizeof(FoodItem));
    FoodItem* R = (FoodItem*)malloc(n2 * sizeof(FoodItem));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (compare_food_items(L[i], R[j], option, donor_hash) <= 0) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

/* Merge Sort implementation - O(n log n) complexity */
void merge_sort_food(FoodItem* items, int l, int r, int sort_by_option, DonorHashMap* donor_hash) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_food(items, l, m, sort_by_option, donor_hash);
        merge_sort_food(items, m + 1, r, sort_by_option, donor_hash);
        merge_food(items, l, m, r, sort_by_option, donor_hash);
    }
}

/* Binary Search by ID string - O(log n) complexity */
int binary_search_food(FoodItem* items, int count, const char* target_id, int* steps) {
    int low = 0;
    int high = count - 1;
    *steps = 0;
    while (low <= high) {
        (*steps)++;
        int mid = low + (high - low) / 2;
        int comp = strcmp(items[mid].id, target_id);
        if (comp == 0) {
            return mid;
        }
        if (comp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

/* Date validation check helper */
static int is_expired_date(Date expiry, Date now) {
    if (expiry.year != now.year) return (expiry.year < now.year);
    if (expiry.month != now.month) return (expiry.month < now.month);
    if (expiry.day != now.day) return (expiry.day < now.day);
    if (expiry.hour != now.hour) return (expiry.hour < now.hour);
    return (expiry.minute < now.minute);
}

/* Food Allocation Matching Engine */
void allocate_food(
    RequestQueue* req_queue,
    PriorityQueue* food_pq,
    TransactionStack* tx_stack,
    FoodItem* food_items,
    int* food_count,
    DonorHashMap* donor_hash,
    NGOHashMap* ngo_hash
) {
    if (is_queue_empty(req_queue)) {
        printf("[!] No pending requests in FIFO queue.\n");
        return;
    }
    if (is_pq_empty(food_pq)) {
        printf("[!] No available food in priority queue.\n");
        return;
    }

    // 1. Dequeue request (FIFO)
    DonationRequest req;
    dequeue(req_queue, &req);

    NGONode* ngo_node = search_ngo_hashmap(ngo_hash, req.ngo_id);
    char ngo_name[100];
    strcpy(ngo_name, (ngo_node) ? ngo_node->data.name : "Unknown NGO");

    printf("\n=========================================\n");
    printf("Processing Request %s for NGO: %s (%s)\n", req.request_id, ngo_name, req.ngo_id);
    printf("Preferred Type: %s | Qty Needed: %.2f kg\n", req.preferred_type, req.quantity_needed);
    printf("=========================================\n");

    int hold_capacity = 20;
    int hold_count = 0;
    FoodItem* hold_items = (FoodItem*)malloc(hold_capacity * sizeof(FoodItem));
    
    // Get current Date (Mocking)
    Date now = {2026, 8, 19, 10, 30}; // current local mock date
    int allocated_any = 0;

    // 2. Scan Min-Heap Priority Queue for available food (Step 5: sorted by expiry)
    while (req.quantity_needed > 0 && !is_pq_empty(food_pq)) {
        FoodItem item;
        extract_min_pq(food_pq, &item);

        // Check if expired
        if (is_expired_date(item.expiry, now)) {
            printf("[-] Discarded EXPIRED food: %s (%s)\n", item.id, item.name);
            for (int i = 0; i < *food_count; i++) {
                if (strcmp(food_items[i].id, item.id) == 0) {
                    strcpy(food_items[i].status, "EXPIRED");
                    break;
                }
            }
            continue;
        }

        // Check type matches
        int match = (strcmp(req.preferred_type, "Any") == 0 ||
                     strcmp(req.preferred_type, "") == 0 ||
                     strcmp(item.type, req.preferred_type) == 0);

        if (match) {
            double allocate_qty = (item.quantity < req.quantity_needed) ? item.quantity : req.quantity_needed;
            req.quantity_needed -= allocate_qty;
            item.quantity -= allocate_qty;

            if (item.quantity <= 0.001) {
                strcpy(item.status, "ALLOCATED");
                item.quantity = 0;
            }

            // Update master record
            for (int i = 0; i < *food_count; i++) {
                if (strcmp(food_items[i].id, item.id) == 0) {
                    food_items[i].quantity = item.quantity;
                    strcpy(food_items[i].status, item.status);
                    break;
                }
            }

            // Create Transaction Log and Push to Stack
            Transaction tx;
            int next_tx_num = 100 + tx_stack->size + 1;
            sprintf(tx.transaction_id, "TX%d", next_tx_num);
            strcpy(tx.food_id, item.id);
            strcpy(tx.donor_id, item.donor_id);
            strcpy(tx.ngo_id, req.ngo_id);
            tx.quantity_allocated = allocate_qty;
            tx.allocation_date = now;

            push_stack(tx_stack, tx);
            allocated_any = 1;

            DonorNode* donor_node = search_donor_hashmap(donor_hash, item.donor_id);
            char donor_name[100];
            strcpy(donor_name, (donor_node) ? donor_node->data.name : "Unknown Donor");

            printf("[+] Allocated %.2f kg of %s (%s) from Donor: %s\n", 
                   allocate_qty, item.name, item.id, donor_name);

            if (strcmp(item.status, "AVAILABLE") == 0) {
                if (hold_count >= hold_capacity) {
                    hold_capacity *= 2;
                    hold_items = realloc(hold_items, hold_capacity * sizeof(FoodItem));
                }
                hold_items[hold_count++] = item;
            }
        } else {
            // Keep in hold list to restore to heap
            if (hold_count >= hold_capacity) {
                hold_capacity *= 2;
                hold_items = realloc(hold_items, hold_capacity * sizeof(FoodItem));
            }
            hold_items[hold_count++] = item;
        }
    }

    // Restore items to heap
    for (int i = 0; i < hold_count; i++) {
        insert_pq(food_pq, hold_items[i]);
    }
    free(hold_items);

    if (allocated_any) {
        if (req.quantity_needed <= 0.001) {
            printf("[✓] Request %s fully satisfied!\n", req.request_id);
        } else {
            printf("[!] Request %s partially satisfied. Remaining: %.2f kg.\n", req.request_id, req.quantity_needed);
            enqueue(req_queue, req); // Re-enqueue remaining quantity
        }
        save_food(food_items, *food_count);
        save_requests(req_queue);
        save_transactions(tx_stack);
    } else {
        printf("[-] No matching food item found. Re-queueing request.\n");
        enqueue(req_queue, req);
    }
    printf("=========================================\n");
}
