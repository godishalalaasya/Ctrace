/* Singly linked list operations for C Trace. */

#include "linkedlist.h"

#include <stdio.h>
#include <stdlib.h>

/* Allocates one node and reports failure instead of returning a bad pointer. */
static ListNode *create_node(int value)
{
    ListNode *node = malloc(sizeof *node);
    if (node == NULL) {
        printf("Memory allocation failed; element not inserted.\n");
        return NULL;
    }

    node->value = value;
    node->next = NULL;
    return node;
}

/* Resets the head pointer and size for a new list. */
void list_init(LinkedList *list)
{
    list->head = NULL;
    list->size = 0;
}

/* Links a new node in front of the current head. */
bool list_insert_head(LinkedList *list, int value)
{
    ListNode *node = create_node(value);
    if (node == NULL) {
        return false;
    }

    node->next = list->head;
    list->head = node;
    list->size++;
    return true;
}

/* Walks to the final node and appends a new node after it. */
bool list_insert_tail(LinkedList *list, int value)
{
    ListNode *node = create_node(value);
    if (node == NULL) {
        return false;
    }

    if (list->head == NULL) {
        list->head = node;
    } else {
        ListNode *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }
    list->size++;
    return true;
}

/* Inserts at a 1-based position by linking through the previous node. */
bool list_insert_position(LinkedList *list, int position, int value)
{
    if (position < 1 || position > list->size + 1) {
        return false;
    }

    if (position == 1) {
        return list_insert_head(list, value);
    }

    ListNode *node = create_node(value);
    if (node == NULL) {
        return false;
    }

    ListNode *previous = list->head;
    for (int i = 1; i < position - 1; i++) {
        previous = previous->next;
    }
    node->next = previous->next;
    previous->next = node;
    list->size++;
    return true;
}

/* Removes the first matching node while keeping the previous link intact. */
bool list_delete_value(LinkedList *list, int value)
{
    ListNode *previous = NULL;
    ListNode *current = list->head;

    while (current != NULL && current->value != value) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    list->size--;
    return true;
}

/* Removes the node at a 1-based position after unlinking it. */
bool list_delete_position(LinkedList *list, int position)
{
    if (position < 1 || position > list->size) {
        return false;
    }

    ListNode *previous = NULL;
    ListNode *current = list->head;
    for (int i = 1; i < position; i++) {
        previous = current;
        current = current->next;
    }

    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    list->size--;
    return true;
}

/* Counts nodes until the requested value is found. */
int list_search(const LinkedList *list, int value)
{
    const ListNode *current = list->head;
    int position = 1;

    while (current != NULL) {
        if (current->value == value) {
            return position;
        }
        current = current->next;
        position++;
    }

    return -1;
}

/* Re-points every node toward its predecessor in a single pass. */
void list_reverse(LinkedList *list)
{
    ListNode *previous = NULL;
    ListNode *current = list->head;

    while (current != NULL) {
        ListNode *next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }

    list->head = previous;
}

/* Follows the links from head to tail and prints each value. */
void list_display(const LinkedList *list)
{
    const ListNode *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

/* Frees each node after saving the next link. */
void list_free(LinkedList *list)
{
    ListNode *current = list->head;
    while (current != NULL) {
        ListNode *next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->size = 0;
}
