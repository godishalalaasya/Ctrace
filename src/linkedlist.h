#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdbool.h>

/* One node in the singly linked list. */
typedef struct ListNode {
    int value;
    struct ListNode *next;
} ListNode;

/* List wrapper holding the head pointer and element count. */
typedef struct {
    ListNode *head;
    int size;
} LinkedList;

/* Creates an empty list. */
void list_init(LinkedList *list);

/* Inserts a value at the head; returns false on allocation failure. */
bool list_insert_head(LinkedList *list, int value);

/* Inserts a value at the tail; returns false on allocation failure. */
bool list_insert_tail(LinkedList *list, int value);

/* Inserts at a 1-based position from 1 through size + 1. */
bool list_insert_position(LinkedList *list, int position, int value);

/* Deletes the first node holding value; returns false when absent. */
bool list_delete_value(LinkedList *list, int value);

/* Deletes the node at a 1-based position. */
bool list_delete_position(LinkedList *list, int position);

/* Returns the 1-based position of value, or -1 when it is absent. */
int list_search(const LinkedList *list, int value);

/* Reverses the link direction in place. */
void list_reverse(LinkedList *list);

/* Prints the list as 10 -> 20 -> 30 -> NULL. */
void list_display(const LinkedList *list);

/* Releases every node and resets the list. */
void list_free(LinkedList *list);

#endif /* LINKEDLIST_H */
