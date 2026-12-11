/* C Trace: menu-driven data structures and algorithms visualizer. */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "linkedlist.h"
#include "queue.h"
#include "searching.h"
#include "sorting.h"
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
        if (feof(stdin)) {
            break;
        }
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
        if (feof(stdin)) {
            break;
        }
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

/* Runs the linked list sub-menu until the user returns to the main menu. */
static void linked_list_menu(void)
{
    LinkedList list;
    list_init(&list);
    clear_screen();

    for (;;) {
        printf("=== Linked List ===\n");
        printf("1. Insert at head\n");
        printf("2. Insert at tail\n");
        printf("3. Insert at position\n");
        printf("4. Delete by value\n");
        printf("5. Delete by position\n");
        printf("6. Search\n");
        printf("7. Reverse\n");
        printf("8. Display\n");
        printf("0. Back\n");

        int choice = get_int("Select an option: ", 0, 8);
        if (feof(stdin) || choice == 0) {
            break;
        }

        switch (choice) {
        case 1: {
            int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
            if (list_insert_head(&list, value)) {
                printf("insert_head(%d)\n", value);
            }
            list_display(&list);
            break;
        }
        case 2: {
            int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
            if (list_insert_tail(&list, value)) {
                printf("insert_tail(%d)\n", value);
            }
            list_display(&list);
            break;
        }
        case 3: {
            char prompt[64];
            int maximum = list.size + 1;
            snprintf(prompt, sizeof prompt,
                     "Position (1-%d, %d = tail): ", maximum, maximum);
            int position = get_int(prompt, 1, maximum);
            int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
            if (list_insert_position(&list, position, value)) {
                printf("insert_position(%d, %d)\n", position, value);
            }
            list_display(&list);
            break;
        }
        case 4: {
            if (list.size == 0) {
                printf("%sList is empty: nothing to delete.%s\n",
                       COLOR_RED, COLOR_RESET);
            } else {
                int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
                if (list_delete_value(&list, value)) {
                    printf("Deleted %d.\n", value);
                } else {
                    printf("Value %d not found.\n", value);
                }
            }
            list_display(&list);
            break;
        }
        case 5: {
            if (list.size == 0) {
                printf("%sList is empty: nothing to delete.%s\n",
                       COLOR_RED, COLOR_RESET);
            } else {
                int position = get_int("Position: ", 1, list.size);
                if (list_delete_position(&list, position)) {
                    printf("Deleted node at position %d.\n", position);
                }
            }
            list_display(&list);
            break;
        }
        case 6: {
            if (list.size == 0) {
                printf("%sList is empty: value not found.%s\n",
                       COLOR_RED, COLOR_RESET);
            } else {
                int value = get_int("Value: ", VALUE_MIN, VALUE_MAX);
                int position = list_search(&list, value);
                if (position < 0) {
                    printf("Value %d not found.\n", value);
                } else {
                    printf("Found %d at position %d.\n", value, position);
                }
            }
            list_display(&list);
            break;
        }
        case 7:
            if (list.size == 0) {
                printf("%sList is empty: nothing to reverse.%s\n",
                       COLOR_RED, COLOR_RESET);
            } else {
                list_reverse(&list);
                printf("reverse()\n");
            }
            list_display(&list);
            break;
        case 8:
            list_display(&list);
            break;
        default:
            break;
        }
        printf("\n");
    }

    list_free(&list);
}

/* Runs the sorting sub-menu and feeds every run a fresh array. */
static void sorting_menu(bool animation_enabled)
{
    clear_screen();

    for (;;) {
        printf("=== Sorting ===\n");
        printf("1. Bubble sort\n");
        printf("2. Selection sort\n");
        printf("3. Insertion sort\n");
        printf("4. Merge sort\n");
        printf("5. Quick sort\n");
        printf("6. Compare all algorithms\n");
        printf("0. Back\n");

        int choice = get_int("Select an option: ", 0, 6);
        if (feof(stdin)) {
            break;
        }
        if (choice == 0) {
            break;
        }

        int arr[ARRAY_MAX];
        int count = 0;
        if (!read_array(arr, &count)) {
            printf("Sorting cancelled.\n\n");
            continue;
        }

        printf("\nOriginal array: ");
        print_array(arr, count);

        if (choice == 6) {
            sort_compare_all(arr, count);
            printf("\n");
            continue;
        }

        SortOptions options = { .animate = animation_enabled, .verbose = true };
        SortStats stats = { 0, 0 };

        switch (choice) {
        case 1:
            printf("\n%sBubble sort%s\n", COLOR_BOLD, COLOR_RESET);
            sort_bubble(arr, count, &options, &stats);
            break;
        case 2:
            printf("\n%sSelection sort%s\n", COLOR_BOLD, COLOR_RESET);
            sort_selection(arr, count, &options, &stats);
            break;
        case 3:
            printf("\n%sInsertion sort%s\n", COLOR_BOLD, COLOR_RESET);
            sort_insertion(arr, count, &options, &stats);
            break;
        case 4:
            printf("\n%sMerge sort%s\n", COLOR_BOLD, COLOR_RESET);
            sort_merge(arr, count, &options, &stats);
            break;
        case 5:
            printf("\n%sQuick sort%s\n", COLOR_BOLD, COLOR_RESET);
            sort_quick(arr, count, &options, &stats);
            break;
        default:
            break;
        }

        printf("Sorted array: ");
        print_array(arr, count);
        printf("\n");
    }
}

/* Runs the searching sub-menu and prepares sorted input when needed. */
static void searching_menu(void)
{
    clear_screen();

    for (;;) {
        printf("=== Searching ===\n");
        printf("1. Linear search\n");
        printf("2. Binary search\n");
        printf("0. Back\n");

        int choice = get_int("Select an option: ", 0, 2);
        if (choice == 0) {
            break;
        }

        int arr[ARRAY_MAX];
        int count = 0;
        if (!read_array(arr, &count)) {
            printf("Search cancelled.\n\n");
            continue;
        }

        printf("\nArray: ");
        print_array(arr, count);

        int target = get_int("Target value: ", VALUE_MIN, VALUE_MAX);

        if (choice == 1) {
            search_linear(arr, count, target);
        } else {
            if (!search_is_sorted(arr, count)) {
                printf("%sWarning: the array is not sorted; "
                       "binary search requires sorted input.%s\n",
                       COLOR_YELLOW, COLOR_RESET);
                int sort_first = get_int(
                    "Sort the array first? (1 = yes, 0 = no): ", 0, 1);
                if (sort_first == 0) {
                    printf("Binary search cancelled.\n\n");
                    continue;
                }

                SortOptions options = { .animate = false, .verbose = false };
                SortStats stats = { 0, 0 };
                sort_insertion(arr, count, &options, &stats);

                printf("Array sorted: ");
                print_array(arr, count);
            }
            search_binary(arr, count, target);
        }
        printf("\n");
    }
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
        if (feof(stdin)) {
            printf("\nEnd of input. Goodbye.\n");
            break;
        }

        switch (choice) {
        case 1:
            stack_menu();
            break;
        case 2:
            queue_menu();
            break;
        case 3:
            linked_list_menu();
            break;
        case 4:
            sorting_menu(animation_enabled);
            break;
        case 5:
            searching_menu();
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

    return EXIT_SUCCESS;
}
