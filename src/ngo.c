#include "../include/ngo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

NGONode* create_ngo_node(NGO ngo) {
    NGONode* node = (NGONode*)malloc(sizeof(NGONode));
    if (node == NULL) {
        perror("Failed to allocate NGONode");
        return NULL;
    }
    node->data = ngo;
    node->next = NULL;
    return node;
}

void insert_ngo(NGONode** head, NGO ngo) {
    NGONode* node = create_ngo_node(ngo);
    if (node == NULL) return;
    node->next = *head;
    *head = node;
}

int delete_ngo(NGONode** head, const char* id) {
    NGONode* curr = *head;
    NGONode* prev = NULL;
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
NGONode* find_ngo_ll(NGONode* head, const char* id) {
    NGONode* curr = head;
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void update_ngo(NGONode* head, const char* id, const char* name, const char* contact, const char* address) {
    NGONode* curr = find_ngo_ll(head, id);
    if (curr != NULL) {
        if (name && strlen(name) > 0) strcpy(curr->data.name, name);
        if (contact && strlen(contact) > 0) strcpy(curr->data.contact, contact);
        if (address && strlen(address) > 0) strcpy(curr->data.address, address);
    }
}

void free_ngo_list(NGONode* head) {
    NGONode* curr = head;
    while (curr != NULL) {
        NGONode* temp = curr;
        curr = curr->next;
        free(temp);
    }
}
