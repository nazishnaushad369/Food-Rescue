#ifndef DONOR_H
#define DONOR_H

#include "system_types.h"

/* Node for Donor Linked List */
typedef struct DonorNode {
    Donor data;
    struct DonorNode* next;
} DonorNode;

/* Donor Linked List Operations */
DonorNode* create_donor_node(Donor donor);
void insert_donor(DonorNode** head, Donor donor);
int delete_donor(DonorNode** head, const char* id);
DonorNode* find_donor_ll(DonorNode* head, const char* id); /* Linear Search */
void update_donor(DonorNode* head, const char* id, const char* name, const char* contact, const char* address);
void free_donor_list(DonorNode* head);

#endif /* DONOR_H */
