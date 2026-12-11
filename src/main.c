/* C Trace: menu-driven data structures and algorithms visualizer. */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "queue.h"
#include "stack.h"
#include "utils.h"

/* Prints the top-level menu and the current animation state. */
static void print_main_menu(bool animation_enabled)
{
    printf("=== C Trace ===\n");
    printf("Animation: %s\n\n", animation_enabled ? "ON" : "OFF");
    printf("1. Stack\n");
    printf("2. Queue\n");
    printf("3. Linked List\n");
    printf("4. Sorting\n");
    printf("5. Searching\n");
    printf("6. Toggle animation (on/off)\n");
    printf("7. Exit\n");
}

/* Runs the stack sub-menu until the user returns to the main menu. */
static void stack_menu(void)
{
    Stack stack;
    stack_init(&stack);
    clear_screen();

    for (;;) {
        printf("=== Stack ===\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Is empty?\n");
        printf("5. Is full?\n");
        printf("6. Display\n");
        printf("0. Back\n");

        int choice = get_int("Select an option: ", 0, 6);
        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1: {
            int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
            if (stack_push(&stack, value)) {
                printf("push(%d)\n", value);
            } else {
                printf("%sStack overflow: cannot push %d (capacity %d).%s\n",
                       COLOR_RED, value, STACK_CAPACITY, COLOR_RESET);
            }
            stack_display(&stack);
            break;
        }
        case 2: {
            int value = 0;
            if (stack_pop(&stack, &value)) {
                printf("pop() -> %d\n", value);
            } else {
                printf("%sStack underflow: nothing to pop.%s\n",
                       COLOR_RED, COLOR_RESET);
            }
            stack_display(&stack);
            break;
        }
        case 3: {
            int value = 0;
            if (stack_peek(&stack, &value)) {
                printf("peek() -> %d\n", value);
            } else {
                printf("%sStack underflow: nothing to peek.%s\n",
                       COLOR_RED, COLOR_RESET);
            }
            stack_display(&stack);
            break;
        }
        case 4:
            printf("Stack is %s.\n",
                   stack_is_empty(&stack) ? "empty" : "not empty");
            stack_display(&stack);
            break;
        case 5:
            printf("Stack is %s.\n",
                   stack_is_full(&stack) ? "full" : "not full");
            stack_display(&stack);
            break;
        case 6:
            stack_display(&stack);
            break;
        default:
            break;
        }
        printf("\n");
    }
}

/* Runs the queue sub-menu until the user returns to the main menu. */
static void queue_menu(void)
{
    Queue queue;
    queue_init(&queue);
    clear_screen();

    for (;;) {
        printf("=== Queue ===\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Front\n");
        printf("4. Is empty?\n");
        printf("5. Is full?\n");
        printf("6. Display\n");
        printf("0. Back\n");

        int choice = get_int("Select an option: ", 0, 6);
        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1: {
            int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
            if (queue_enqueue(&queue, value)) {
                printf("enqueue(%d)\n", value);
            } else {
                printf("%sQueue overflow: cannot enqueue %d (capacity %d).%s\n",
                       COLOR_RED, value, QUEUE_CAPACITY, COLOR_RESET);
            }
            queue_display(&queue);
            break;
        }
        case 2: {
            int value = 0;
            if (queue_dequeue(&queue, &value)) {
                printf("dequeue() -> %d\n", value);
            } else {
                printf("%sQueue underflow: nothing to dequeue.%s\n",
                       COLOR_RED, COLOR_RESET);
            }
            queue_display(&queue);
            break;
        }
        case 3: {
            int value = 0;
            if (queue_front(&queue, &value)) {
                printf("front() -> %d\n", value);
            } else {
                printf("%sQueue underflow: nothing at the front.%s\n",
                       COLOR_RED, COLOR_RESET);
            }
            queue_display(&queue);
            break;
        }
        case 4:
            printf("Queue is %s.\n",
                   queue_is_empty(&queue) ? "empty" : "not empty");
            queue_display(&queue);
            break;
        case 5:
            printf("Queue is %s.\n",
                   queue_is_full(&queue) ? "full" : "not full");
            queue_display(&queue);
            break;
        case 6:
            queue_display(&queue);
            break;
        default:
            break;
        }
        printf("\n");
    }
}

/* Temporary placeholder used until each section is implemented. */
static void placeholder_menu(const char *name)
{
    printf("=== %s ===\n\n", name);
    printf("This section will be added in a later phase.\n\n");
    (void)get_int("Press 0 to return: ", 0, 0);
}

/* Runs the main menu loop until the user exits. */
int main(void)
{
    bool animation_enabled = false;

    srand((unsigned int)time(NULL));

    for (;;) {
        clear_screen();
        print_main_menu(animation_enabled);

        int choice = get_int("Select an option: ", 1, 7);
        switch (choice) {
        case 1:
            stack_menu();
            break;
        case 2:
            queue_menu();
            break;
        case 3:
            placeholder_menu("Linked List");
            break;
        case 4:
            placeholder_menu("Sorting");
            break;
        case 5:
            placeholder_menu("Searching");
            break;
        case 6:
            animation_enabled = !animation_enabled;
            break;
        case 7:
            clear_screen();
            printf("Goodbye.\n");
            return EXIT_SUCCESS;
        default:
            break;
        }
    }
}
