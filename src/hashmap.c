#include "../include/hashmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned long djb2_hash(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    return hash % HASH_SIZE;
}

/* Donor HashMap Operations */
DonorHashMap* create_donor_hashmap() {
    DonorHashMap* map = (DonorHashMap*)malloc(sizeof(DonorHashMap));
    if (map == NULL) return NULL;
    for (int i = 0; i < HASH_SIZE; i++) {
        map->buckets[i] = NULL;
    }
    return map;
}

void insert_donor_hashmap(DonorHashMap* map, DonorNode* node) {
    if (map == NULL || node == NULL) return;
    unsigned long idx = djb2_hash(node->data.id);
    
    DonorNode* wrapper = create_donor_node(node->data);
    if (wrapper == NULL) return;
    
    wrapper->next = map->buckets[idx];
    map->buckets[idx] = wrapper;
}

DonorNode* search_donor_hashmap(DonorHashMap* map, const char* id) {
    if (map == NULL) return NULL;
    unsigned long idx = djb2_hash(id);
    DonorNode* curr = map->buckets[idx];
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int delete_donor_hashmap(DonorHashMap* map, const char* id) {
    if (map == NULL) return 0;
    unsigned long idx = djb2_hash(id);
    DonorNode* curr = map->buckets[idx];
    DonorNode* prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            if (prev == NULL) {
                map->buckets[idx] = curr->next;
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

void free_donor_hashmap(DonorHashMap* map) {
    if (map == NULL) return;
    for (int i = 0; i < HASH_SIZE; i++) {
        DonorNode* curr = map->buckets[i];
        while (curr != NULL) {
            DonorNode* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(map);
}

/* NGO HashMap Operations */
NGOHashMap* create_ngo_hashmap() {
    NGOHashMap* map = (NGOHashMap*)malloc(sizeof(NGOHashMap));
    if (map == NULL) return NULL;
    for (int i = 0; i < HASH_SIZE; i++) {
        map->buckets[i] = NULL;
    }
    return map;
}

void insert_ngo_hashmap(NGOHashMap* map, NGONode* node) {
    if (map == NULL || node == NULL) return;
    unsigned long idx = djb2_hash(node->data.id);
    
    NGONode* wrapper = create_ngo_node(node->data);
    if (wrapper == NULL) return;
    
    wrapper->next = map->buckets[idx];
    map->buckets[idx] = wrapper;
}

NGONode* search_ngo_hashmap(NGOHashMap* map, const char* id) {
    if (map == NULL) return NULL;
    unsigned long idx = djb2_hash(id);
    NGONode* curr = map->buckets[idx];
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int delete_ngo_hashmap(NGOHashMap* map, const char* id) {
    if (map == NULL) return 0;
    unsigned long idx = djb2_hash(id);
    NGONode* curr = map->buckets[idx];
    NGONode* prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            if (prev == NULL) {
                map->buckets[idx] = curr->next;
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

void free_ngo_hashmap(NGOHashMap* map) {
    if (map == NULL) return;
    for (int i = 0; i < HASH_SIZE; i++) {
        NGONode* curr = map->buckets[i];
        while (curr != NULL) {
            NGONode* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    free(map);
}
