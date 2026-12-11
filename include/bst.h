#ifndef BST_H
#define BST_H

#include "system_types.h"

/* Binary Search Tree node representing a food item in the inventory */
typedef struct BSTNode {
    FoodItem data;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

/* BST Operations */
BSTNode* insert_bst(BSTNode* root, FoodItem item);
BSTNode* search_bst(BSTNode* root, const char* id);
BSTNode* delete_bst(BSTNode* root, Date expiry, const char* id);
void inorder_traversal(BSTNode* root);
void preorder_traversal(BSTNode* root);
void postorder_traversal(BSTNode* root);
int collect_bst_inorder(BSTNode* root, FoodItem* arr, int max_items, int count);
int collect_bst_preorder(BSTNode* root, FoodItem* arr, int max_items, int count);
int collect_bst_postorder(BSTNode* root, FoodItem* arr, int max_items, int count);
void free_bst(BSTNode* root);

#endif /* BST_H */
