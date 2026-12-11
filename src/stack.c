/* Array-based stack operations for C Trace. */

#include "stack.h"

#include <stdio.h>

/* Prepares a stack for use by marking it empty. */
void stack_init(Stack *stack)
{
    stack->top = -1;
}

/* Adds one value on top of the stack when space remains. */
bool stack_push(Stack *stack, int value)
{
    if (stack_is_full(stack)) {
        return false;
    }

    stack->top++;
    stack->items[stack->top] = value;
    return true;
}

/* Removes the most recently pushed value when the stack is not empty. */
bool stack_pop(Stack *stack, int *out)
{
    if (stack_is_empty(stack)) {
        return false;
    }

    if (out != NULL) {
        *out = stack->items[stack->top];
    }
    stack->top--;
    return true;
}

/* Reads the most recently pushed value without changing the stack. */
bool stack_peek(const Stack *stack, int *out)
{
    if (stack_is_empty(stack)) {
        return false;
    }

    if (out != NULL) {
        *out = stack->items[stack->top];
    }
    return true;
}

/* Returns true when top points below the first array slot. */
bool stack_is_empty(const Stack *stack)
{
    return stack->top < 0;
}

/* Returns true when every slot in the backing array is occupied. */
bool stack_is_full(const Stack *stack)
{
    return stack->top >= STACK_CAPACITY - 1;
}

/* Draws the active portion of the array from bottom to top. */
void stack_display(const Stack *stack)
{
    printf("[");
    for (int i = 0; i <= stack->top; i++) {
        if (i > 0) {
            printf(" | ");
        }
        printf("%d", stack->items[i]);
    }
    printf("] <- top");

    if (stack_is_empty(stack)) {
        printf("  (empty)");
    }
    printf("\n");
}
