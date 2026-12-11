#include "../include/file_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(path) _mkdir(path)
#else
#include <sys/stat.h>
#define make_dir(path) mkdir(path, 0777)
#endif

/* Helper to split a line by the pipe symbol '|' */
static void split_by_pipe(char* line, char fields[][256], int max_fields) {
    int f_idx = 0;
    int char_idx = 0;
    int len = strlen(line);
    
    for (int i = 0; i < len && f_idx < max_fields; i++) {
        if (line[i] == '|' || line[i] == '\n' || line[i] == '\r') {
            fields[f_idx][char_idx] = '\0';
            f_idx++;
            char_idx = 0;
            if (line[i] == '\n' || line[i] == '\r') {
                break;
            }
        } else {
            if (char_idx < 255) {
                fields[f_idx][char_idx++] = line[i];
            }
        }
    }
    while (f_idx < max_fields) {
        fields[f_idx][0] = '\0';
        f_idx++;
    }
}

/* Ensures target data directories exist */
void ensure_data_directory() {
    make_dir("data");
}

/* Saves Donors to flat text file */
int save_donors(DonorNode* head) {
    ensure_data_directory();
    FILE* fp = fopen(DONOR_FILE, "w");
    if (fp == NULL) {
        perror("Failed to open donors file");
        return 0;
    }
    
    DonorNode* curr = head;
    while (curr != NULL) {
        fprintf(fp, "%s|%s|%s|%s|%s|%s\n", 
                curr->data.id, 
                curr->data.name, 
                curr->data.contact, 
                curr->data.address,
                curr->data.username,
                curr->data.password);
        curr = curr->next;
    }
    
    fclose(fp);
    return 1;
}

/* Loads Donors from file, building linked list and separate chained hash map indices */
int load_donors(DonorNode** head, DonorHashMap* map) {
    FILE* fp = fopen(DONOR_FILE, "r");
    if (fp == NULL) return 0;
    
    char line[512];
    char fields[6][256];
    *head = NULL;
    
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) <= 1) continue;
        split_by_pipe(line, fields, 6);
        
        Donor d;
        strcpy(d.id, fields[0]);
        strcpy(d.name, fields[1]);
        strcpy(d.contact, fields[2]);
        strcpy(d.address, fields[3]);
        strcpy(d.username, fields[4]);
        strcpy(d.password, fields[5]);
        
        // If loaded username is empty, auto-generate from ID
        if (strlen(d.username) == 0) {
            sprintf(d.username, "donor_%s", d.id);
            strcpy(d.password, "donor123");
        }
        
        insert_donor(head, d);
        if (*head != NULL) {
            insert_donor_hashmap(map, *head);
        }
    }
    
    fclose(fp);
    return 1;
}

/* Saves NGOs to flat text file */
int save_ngos(NGONode* head) {
    ensure_data_directory();
    FILE* fp = fopen(NGO_FILE, "w");
    if (fp == NULL) {
        perror("Failed to open ngos file");
        return 0;
    }
    
    NGONode* curr = head;
    while (curr != NULL) {
        fprintf(fp, "%s|%s|%s|%s|%s|%s\n", 
                curr->data.id, 
                curr->data.name, 
                curr->data.contact, 
                curr->data.address,
                curr->data.username,
                curr->data.password);
        curr = curr->next;
    }
    
    fclose(fp);
    return 1;
}

/* Loads NGOs from file, building linked list and separate chained hash map indices */
int load_ngos(NGONode** head, NGOHashMap* map) {
    FILE* fp = fopen(NGO_FILE, "r");
    if (fp == NULL) return 0;
    
    char line[512];
    char fields[6][256];
    *head = NULL;
    
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) <= 1) continue;
        split_by_pipe(line, fields, 6);
        
        NGO ngo;
        strcpy(ngo.id, fields[0]);
        strcpy(ngo.name, fields[1]);
        strcpy(ngo.contact, fields[2]);
        strcpy(ngo.address, fields[3]);
        strcpy(ngo.username, fields[4]);
        strcpy(ngo.password, fields[5]);
        
        // If loaded username is empty, auto-generate from ID
        if (strlen(ngo.username) == 0) {
            sprintf(ngo.username, "ngo_%s", ngo.id);
            strcpy(ngo.password, "ngo123");
        }
        
        insert_ngo(head, ngo);
        if (*head != NULL) {
            insert_ngo_hashmap(map, *head);
        }
    }
    
    fclose(fp);
    return 1;
}

/* Saves Food Item array to text file */
int save_food(FoodItem* items, int count) {
    ensure_data_directory();
    FILE* fp = fopen(FOOD_FILE, "w");
    if (fp == NULL) {
        perror("Failed to open food file");
        return 0;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%s|%s|%.2f|%d-%d-%d-%d-%d|%s\n", 
                items[i].id, 
                items[i].donor_id, 
                items[i].name, 
                items[i].type, 
                items[i].quantity, 
                items[i].expiry.year, 
                items[i].expiry.month, 
                items[i].expiry.day, 
                items[i].expiry.hour, 
                items[i].expiry.minute, 
                items[i].status);
    }
    
    fclose(fp);
    return 1;
}

/* Loads Food Items, loading AVAILABLE items into Heap Priority Queue */
int load_food(FoodItem** out_items, int* out_count, PriorityQueue* pq) {
    FILE* fp = fopen(FOOD_FILE, "r");
    if (fp == NULL) {
        *out_items = NULL;
        *out_count = 0;
        return 0;
    }
    
    int count = 0;
    int cap = 20;
    FoodItem* list = (FoodItem*)malloc(cap * sizeof(FoodItem));
    if (list == NULL) {
        fclose(fp);
        return 0;
    }
    
    char line[512];
    char fields[7][256];
    
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) <= 1) continue;
        split_by_pipe(line, fields, 7);
        
        if (count >= cap) {
            cap *= 2;
            FoodItem* temp = realloc(list, cap * sizeof(FoodItem));
            if (temp == NULL) {
                free(list);
                fclose(fp);
                return 0;
            }
            list = temp;
        }
        
        FoodItem item;
        strcpy(item.id, fields[0]);
        strcpy(item.donor_id, fields[1]);
        strcpy(item.name, fields[2]);
        strcpy(item.type, fields[3]);
        item.quantity = atof(fields[4]);
        
        sscanf(fields[5], "%d-%d-%d-%d-%d", 
               &item.expiry.year, 
               &item.expiry.month, 
               &item.expiry.day, 
               &item.expiry.hour, 
               &item.expiry.minute);
               
        strcpy(item.status, fields[6]);
        
        list[count] = item;
        count++;
        
        if (strcmp(item.status, "AVAILABLE") == 0) {
            insert_pq(pq, item);
        }
    }
    
    fclose(fp);
    *out_items = list;
    *out_count = count;
    return 1;
}

/* Saves Request Queue contents to text file */
int save_requests(RequestQueue* q) {
    ensure_data_directory();
    FILE* fp = fopen(REQUEST_FILE, "w");
    if (fp == NULL) {
        perror("Failed to open requests file");
        return 0;
    }
    
    if (q != NULL) {
        RequestNode* curr = q->front;
        while (curr != NULL) {
            fprintf(fp, "%s|%s|%s|%.2f|%d-%d-%d-%d-%d\n", 
                    curr->data.request_id, 
                    curr->data.ngo_id, 
                    curr->data.preferred_type, 
                    curr->data.quantity_needed, 
                    curr->data.request_date.year, 
                    curr->data.request_date.month, 
                    curr->data.request_date.day, 
                    curr->data.request_date.hour, 
                    curr->data.request_date.minute);
            curr = curr->next;
        }
    }
    
    fclose(fp);
    return 1;
}

/* Loads pending requests, restoring them in FIFO order */
int load_requests(RequestQueue* q) {
    FILE* fp = fopen(REQUEST_FILE, "r");
    if (fp == NULL) return 0;
    
    char line[512];
    char fields[5][256];
    
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) <= 1) continue;
        split_by_pipe(line, fields, 5);
        
        DonationRequest req;
        strcpy(req.request_id, fields[0]);
        strcpy(req.ngo_id, fields[1]);
        strcpy(req.preferred_type, fields[2]);
        req.quantity_needed = atof(fields[3]);
        
        sscanf(fields[4], "%d-%d-%d-%d-%d", 
               &req.request_date.year, 
               &req.request_date.month, 
               &req.request_date.day, 
               &req.request_date.hour, 
               &req.request_date.minute);
               
        enqueue(q, req);
    }
    
    fclose(fp);
    return 1;
}

/* Saves Transaction Stack records to text file */
int save_transactions(TransactionStack* s) {
    ensure_data_directory();
    FILE* fp = fopen(TRANSACTION_FILE, "w");
    if (fp == NULL) {
        perror("Failed to open transactions file");
        return 0;
    }
    
    if (s != NULL) {
        TransactionNode* curr = s->top;
        while (curr != NULL) {
            fprintf(fp, "%s|%s|%s|%s|%.2f|%d-%d-%d-%d-%d\n", 
                    curr->data.transaction_id, 
                    curr->data.food_id, 
                    curr->data.donor_id, 
                    curr->data.ngo_id, 
                    curr->data.quantity_allocated, 
                    curr->data.allocation_date.year, 
                    curr->data.allocation_date.month, 
                    curr->data.allocation_date.day, 
                    curr->data.allocation_date.hour, 
                    curr->data.allocation_date.minute);
            curr = curr->next;
        }
    }
    
    fclose(fp);
    return 1;
}

/* Loads Transactions, preserving LIFO order */
int load_transactions(TransactionStack* s) {
    FILE* fp = fopen(TRANSACTION_FILE, "r");
    if (fp == NULL) return 0;
    
    int count = 0;
    int cap = 20;
    Transaction* arr = (Transaction*)malloc(cap * sizeof(Transaction));
    if (arr == NULL) {
        fclose(fp);
        return 0;
    }
    
    char line[512];
    char fields[6][256];
    
    while (fgets(line, sizeof(line), fp)) {
        if (strlen(line) <= 1) continue;
        split_by_pipe(line, fields, 6);
        
        if (count >= cap) {
            cap *= 2;
            Transaction* temp = realloc(arr, cap * sizeof(Transaction));
            if (temp == NULL) {
                free(arr);
                fclose(fp);
                return 0;
            }
            arr = temp;
        }
        
        Transaction tx;
        strcpy(tx.transaction_id, fields[0]);
        strcpy(tx.food_id, fields[1]);
        strcpy(tx.donor_id, fields[2]);
        strcpy(tx.ngo_id, fields[3]);
        tx.quantity_allocated = atof(fields[4]);
        
        sscanf(fields[5], "%d-%d-%d-%d-%d", 
               &tx.allocation_date.year, 
               &tx.allocation_date.month, 
               &tx.allocation_date.day, 
               &tx.allocation_date.hour, 
               &tx.allocation_date.minute);
               
        arr[count] = tx;
        count++;
    }
    
    fclose(fp);
    
    for (int i = count - 1; i >= 0; i--) {
        push_stack(s, arr[i]);
    }
    
    free(arr);
    return 1;
}
