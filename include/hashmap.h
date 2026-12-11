#ifndef HASHMAP_H
#define HASHMAP_H

#include "system_types.h"
#include "donor.h"
#include "ngo.h"

#define HASH_SIZE 17

/* Hash Tables using separate chaining (linked list buckets) */
typedef struct {
    DonorNode* buckets[HASH_SIZE];
} DonorHashMap;

typedef struct {
    NGONode* buckets[HASH_SIZE];
} NGOHashMap;

/* Hash Map Operations */
unsigned long djb2_hash(const char* str);

DonorHashMap* create_donor_hashmap();
void insert_donor_hashmap(DonorHashMap* map, DonorNode* node);
DonorNode* search_donor_hashmap(DonorHashMap* map, const char* id);
int delete_donor_hashmap(DonorHashMap* map, const char* id);
void free_donor_hashmap(DonorHashMap* map);

NGOHashMap* create_ngo_hashmap();
void insert_ngo_hashmap(NGOHashMap* map, NGONode* node);
NGONode* search_ngo_hashmap(NGOHashMap* map, const char* id);
int delete_ngo_hashmap(NGOHashMap* map, const char* id);
void free_ngo_hashmap(NGOHashMap* map);

#endif /* HASHMAP_H */
