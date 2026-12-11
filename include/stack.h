#ifndef STACK_H
#define STACK_H

#include "system_types.h"

/* Node representing a transaction record in the Stack */
typedef struct TransactionNode {
    Transaction data;
    struct TransactionNode* next;
} TransactionNode;

/* LIFO Stack structure to track recent transactions */
typedef struct {
    TransactionNode* top;
    int size;
} TransactionStack;

/* Double Stack for Operand Stack */
typedef struct DoubleStackNode {
    double data;
    struct DoubleStackNode* next;
} DoubleStackNode;

typedef struct {
    DoubleStackNode* top;
} DoubleStack;

/* Char Stack for Operator Stack */
typedef struct CharStackNode {
    char data;
    struct CharStackNode* next;
} CharStackNode;

typedef struct {
    CharStackNode* top;
} CharStack;

/* Stack operations */
TransactionStack* create_stack();
void push_stack(TransactionStack* s, Transaction tx);
int pop_stack(TransactionStack* s, Transaction* out_tx);
int is_stack_empty(TransactionStack* s);
void free_stack(TransactionStack* s);

/* Expression Evaluator Operations */
double evaluate_priority_expression(const char* expression, double urgency, double distance);

#endif /* STACK_H */
