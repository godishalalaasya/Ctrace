#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/* Maximum number of values held by the array-based stack. */
#define STACK_CAPACITY 8

/* Fixed-size stack with top stored as an array index (-1 means empty). */
typedef struct {
    int items[STACK_CAPACITY];
    int top;
} Stack;

/* Sets an empty stack's top index to -1. */
void stack_init(Stack *stack);

/* Pushes a value; returns false when the stack is full. */
bool stack_push(Stack *stack, int value);

/* Removes the top value through out; returns false when empty. */
bool stack_pop(Stack *stack, int *out);

/* Copies the top value through out without removing it. */
bool stack_peek(const Stack *stack, int *out);

/* Reports whether the stack holds no values. */
bool stack_is_empty(const Stack *stack);

/* Reports whether the stack has reached its capacity. */
bool stack_is_full(const Stack *stack);

/* Prints the stack from bottom to top with a top marker. */
void stack_display(const Stack *stack);

#endif /* STACK_H */
