#include "../include/bst.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Expiry Date comparison helper from food.c */
extern int compare_dates_food(Date d1, Date d2);

/* Inserts food records in the BST sorted by expiry date */
BSTNode* insert_bst(BSTNode* root, FoodItem item) {
    if (root == NULL) {
        BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
        if (node == NULL) {
            perror("Failed to allocate BSTNode");
            return NULL;
        }
        node->data = item;
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    int comp = compare_dates_food(item.expiry, root->data.expiry);
    if (comp < 0) {
        root->left = insert_bst(root->left, item);
    } else if (comp > 0) {
        root->right = insert_bst(root->right, item);
    } else {
        if (strcmp(item.id, root->data.id) < 0) {
            root->left = insert_bst(root->left, item);
        } else {
            root->right = insert_bst(root->right, item);
        }
    }
    return root;
}

/* Searches food record by ID */
BSTNode* search_bst(BSTNode* root, const char* id) {
    if (root == NULL) return NULL;
    if (strcmp(root->data.id, id) == 0) return root;

    BSTNode* left_res = search_bst(root->left, id);
    if (left_res != NULL) return left_res;

    return search_bst(root->right, id);
}

/* Min value node finder for successor lookup in deletion */
static BSTNode* min_value_node(BSTNode* node) {
    BSTNode* current = node;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

/* Deletes a node from the BST based on Expiry Date and ID */
BSTNode* delete_bst(BSTNode* root, Date expiry, const char* id) {
    if (root == NULL) return root;

    int comp = compare_dates_food(expiry, root->data.expiry);
    if (comp < 0) {
        root->left = delete_bst(root->left, expiry, id);
    } else if (comp > 0) {
        root->right = delete_bst(root->right, expiry, id);
    } else {
        if (strcmp(root->data.id, id) != 0) {
            if (strcmp(id, root->data.id) < 0) {
                root->left = delete_bst(root->left, expiry, id);
            } else {
                root->right = delete_bst(root->right, expiry, id);
            }
        } else {
            // Node matches!
            if (root->left == NULL) {
                BSTNode* temp = root->right;
                free(root);
                return temp;
            } else if (root->right == NULL) {
                BSTNode* temp = root->left;
                free(root);
                return temp;
            }

            // Node has two children: get inorder successor
            BSTNode* temp = min_value_node(root->right);
            root->data = temp->data;
            root->right = delete_bst(root->right, temp->data.expiry, temp->data.id);
        }
    }
    return root;
}

/* Print node helper */
static void print_food_node(FoodItem item) {
    printf("%-8s | %-25s | %-12s | %-10.2f | %04d-%02d-%02d %02d:%02d | %-10s | %-10s\n", 
           item.id, item.name, item.type, item.quantity, 
           item.expiry.year, item.expiry.month, item.expiry.day, item.expiry.hour, item.expiry.minute,
           item.donor_id, item.status);
}

/* Traversal display implementations */
void inorder_traversal(BSTNode* root) {
    if (root == NULL) return;
    inorder_traversal(root->left);
    print_food_node(root->data);
    inorder_traversal(root->right);
}

void preorder_traversal(BSTNode* root) {
    if (root == NULL) return;
    print_food_node(root->data);
    preorder_traversal(root->left);
    preorder_traversal(root->right);
}

void postorder_traversal(BSTNode* root) {
    if (root == NULL) return;
    postorder_traversal(root->left);
    postorder_traversal(root->right);
    print_food_node(root->data);
}

/* Traversal collector functions into array for serialization/API */
int collect_bst_inorder(BSTNode* root, FoodItem* arr, int max_items, int count) {
    if (root == NULL || count >= max_items) return count;
    count = collect_bst_inorder(root->left, arr, max_items, count);
    if (count < max_items) {
        arr[count++] = root->data;
    }
    count = collect_bst_inorder(root->right, arr, max_items, count);
    return count;
}

int collect_bst_preorder(BSTNode* root, FoodItem* arr, int max_items, int count) {
    if (root == NULL || count >= max_items) return count;
    if (count < max_items) {
        arr[count++] = root->data;
    }
    count = collect_bst_preorder(root->left, arr, max_items, count);
    count = collect_bst_preorder(root->right, arr, max_items, count);
    return count;
}

int collect_bst_postorder(BSTNode* root, FoodItem* arr, int max_items, int count) {
    if (root == NULL || count >= max_items) return count;
    count = collect_bst_postorder(root->left, arr, max_items, count);
    count = collect_bst_postorder(root->right, arr, max_items, count);
    if (count < max_items) {
        arr[count++] = root->data;
    }
    return count;
}

void free_bst(BSTNode* root) {
    if (root == NULL) return;
    free_bst(root->left);
    free_bst(root->right);
    free(root);
}

