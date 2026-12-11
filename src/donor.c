#include "../include/donor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

DonorNode* create_donor_node(Donor donor) {
    DonorNode* node = (DonorNode*)malloc(sizeof(DonorNode));
    if (node == NULL) {
        perror("Failed to allocate DonorNode");
        return NULL;
    }
    node->data = donor;
    node->next = NULL;
    return node;
}

void insert_donor(DonorNode** head, Donor donor) {
    DonorNode* node = create_donor_node(donor);
    if (node == NULL) return;
    node->next = *head;
    *head = node;
}

int delete_donor(DonorNode** head, const char* id) {
    DonorNode* curr = *head;
    DonorNode* prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            if (prev == NULL) {
                *head = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

/* Explicit Linear (sequential) Search on linked list */
DonorNode* find_donor_ll(DonorNode* head, const char* id) {
    DonorNode* curr = head;
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void update_donor(DonorNode* head, const char* id, const char* name, const char* contact, const char* address) {
    DonorNode* curr = find_donor_ll(head, id);
    if (curr != NULL) {
        if (name && strlen(name) > 0) strcpy(curr->data.name, name);
        if (contact && strlen(contact) > 0) strcpy(curr->data.contact, contact);
        if (address && strlen(address) > 0) strcpy(curr->data.address, address);
    }
}

void free_donor_list(DonorNode* head) {
    DonorNode* curr = head;
    while (curr != NULL) {
        DonorNode* temp = curr;
        curr = curr->next;
        free(temp);
    }
}
