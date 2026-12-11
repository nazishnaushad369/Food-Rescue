#include "../include/stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Creates a new empty transaction stack */
TransactionStack* create_stack() {
    TransactionStack* s = (TransactionStack*)malloc(sizeof(TransactionStack));
    if (s == NULL) {
        perror("Failed to allocate TransactionStack");
        return NULL;
    }
    s->top = NULL;
    s->size = 0;
    return s;
}

void push_stack(TransactionStack* s, Transaction tx) {
    if (s == NULL) return;
    TransactionNode* node = (TransactionNode*)malloc(sizeof(TransactionNode));
    if (node == NULL) {
        perror("Failed to allocate TransactionNode");
        return;
    }
    node->data = tx;
    node->next = s->top;
    s->top = node;
    s->size++;
}

int pop_stack(TransactionStack* s, Transaction* out_tx) {
    if (s == NULL || s->top == NULL) return 0;
    TransactionNode* temp = s->top;
    if (out_tx) *out_tx = temp->data;
    s->top = s->top->next;
    free(temp);
    s->size--;
    return 1;
}

int is_stack_empty(TransactionStack* s) {
    return (s == NULL || s->top == NULL);
}

void free_stack(TransactionStack* s) {
    if (s == NULL) return;
    TransactionNode* curr = s->top;
    while (curr != NULL) {
        TransactionNode* temp = curr;
        curr = curr->next;
        free(temp);
    }
    free(s);
}

/* Helper double stack operations */
static void push_double(DoubleStack* s, double val) {
    DoubleStackNode* node = (DoubleStackNode*)malloc(sizeof(DoubleStackNode));
    if (node) {
        node->data = val;
        node->next = s->top;
        s->top = node;
    }
}

static double pop_double(DoubleStack* s) {
    if (s->top == NULL) return 0.0;
    DoubleStackNode* temp = s->top;
    double val = temp->data;
    s->top = s->top->next;
    free(temp);
    return val;
}

static int is_double_stack_empty(DoubleStack* s) {
    return s->top == NULL;
}

/* Helper char stack operations */
static void push_char(CharStack* s, char val) {
    CharStackNode* node = (CharStackNode*)malloc(sizeof(CharStackNode));
    if (node) {
        node->data = val;
        node->next = s->top;
        s->top = node;
    }
}

static char pop_char(CharStack* s) {
    if (s->top == NULL) return '\0';
    CharStackNode* temp = s->top;
    char val = temp->data;
    s->top = s->top->next;
    free(temp);
    return val;
}

static char peek_char(CharStack* s) {
    if (s->top == NULL) return '\0';
    return s->top->data;
}

static int is_char_stack_empty(CharStack* s) {
    return s->top == NULL;
}

static int get_precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

static double apply_operator(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? (a / b) : 0;
    }
    return 0;
}

/* Infix Expression Evaluator using operators & operands stacks */
double evaluate_priority_expression(const char* expression, double urgency, double distance) {
    DoubleStack values = {NULL};
    CharStack operators = {NULL};

    int i = 0;
    int len = (int)strlen(expression);
    while (i < len) {
        if (expression[i] == ' ' || expression[i] == '\t' || expression[i] == '\r' || expression[i] == '\n') {
            i++;
            continue;
        }

        if (expression[i] == '(') {
            push_char(&operators, '(');
            i++;
        }
        else if (expression[i] == 'U' || expression[i] == 'u') {
            push_double(&values, urgency);
            i++;
        }
        else if (expression[i] == 'D' || expression[i] == 'd') {
            push_double(&values, distance);
            i++;
        }
        else if ((expression[i] >= '0' && expression[i] <= '9') || expression[i] == '.') {
            char num_buf[32];
            int num_len = 0;
            while (i < len && ((expression[i] >= '0' && expression[i] <= '9') || expression[i] == '.')) {
                if (num_len < 31) {
                    num_buf[num_len++] = expression[i];
                }
                i++;
            }
            num_buf[num_len] = '\0';
            push_double(&values, atof(num_buf));
        }
        else if (expression[i] == ')') {
            while (!is_char_stack_empty(&operators) && peek_char(&operators) != '(') {
                double val2 = pop_double(&values);
                double val1 = pop_double(&values);
                char op = pop_char(&operators);
                push_double(&values, apply_operator(val1, val2, op));
            }
            if (!is_char_stack_empty(&operators)) {
                pop_char(&operators); // pop '('
            }
            i++;
        }
        else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
            while (!is_char_stack_empty(&operators) && get_precedence(peek_char(&operators)) >= get_precedence(expression[i])) {
                double val2 = pop_double(&values);
                double val1 = pop_double(&values);
                char op = pop_char(&operators);
                push_double(&values, apply_operator(val1, val2, op));
            }
            push_char(&operators, expression[i]);
            i++;
        }
        else {
            i++;
        }
    }

    while (!is_char_stack_empty(&operators)) {
        double val2 = pop_double(&values);
        double val1 = pop_double(&values);
        char op = pop_char(&operators);
        push_double(&values, apply_operator(val1, val2, op));
    }

    double result = 0.0;
    if (!is_double_stack_empty(&values)) {
        result = pop_double(&values);
    }

    while (!is_double_stack_empty(&values)) pop_double(&values);
    while (!is_char_stack_empty(&operators)) pop_char(&operators);

    return result;
}
