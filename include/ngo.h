#ifndef NGO_H
#define NGO_H

#include "system_types.h"

/* Node for NGO Linked List */
typedef struct NGONode {
    NGO data;
    struct NGONode* next;
} NGONode;

/* NGO Linked List Operations */
NGONode* create_ngo_node(NGO ngo);
void insert_ngo(NGONode** head, NGO ngo);
int delete_ngo(NGONode** head, const char* id);
NGONode* find_ngo_ll(NGONode* head, const char* id); /* Linear Search */
void update_ngo(NGONode* head, const char* id, const char* name, const char* contact, const char* address);
void free_ngo_list(NGONode* head);

#endif /* NGO_H */
