/* Circular array queue operations for C Trace. */

#include "queue.h"

#include <stdio.h>

/* Prints a caret beneath one slot of the queue diagram. */
static void print_marker(int slot, const char *label)
{
    int spaces = 8 + slot * 5 + 3;
    for (int i = 0; i < spaces; i++) {
        putchar(' ');
    }
    printf("^ %s\n", label);
}

/* Resets all queue indices for an empty queue. */
void queue_init(Queue *queue)
{
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
}

/* Stores a value at rear and advances rear with wrap-around. */
bool queue_enqueue(Queue *queue, int value)
{
    if (queue_is_full(queue)) {
        return false;
    }

    queue->items[queue->rear] = value;
    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->count++;
    return true;
}

/* Removes the oldest value and advances front with wrap-around. */
bool queue_dequeue(Queue *queue, int *out)
{
    if (queue_is_empty(queue)) {
        return false;
    }

    if (out != NULL) {
        *out = queue->items[queue->front];
    }
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->count--;
    return true;
}

/* Reads the oldest value without changing the queue. */
bool queue_front(const Queue *queue, int *out)
{
    if (queue_is_empty(queue)) {
        return false;
    }

    if (out != NULL) {
        *out = queue->items[queue->front];
    }
    return true;
}

/* Returns true when no slot currently holds a live value. */
bool queue_is_empty(const Queue *queue)
{
    return queue->count == 0;
}

/* Returns true when the live count matches the backing capacity. */
bool queue_is_full(const Queue *queue)
{
    return queue->count == QUEUE_CAPACITY;
}

/* Prints all slots in physical order so wrap-around stays visible. */
void queue_display(const Queue *queue)
{
    printf("index : ");
    for (int i = 0; i < QUEUE_CAPACITY; i++) {
        printf("%4d ", i);
    }
    printf("\n");

    printf("slots : ");
    for (int i = 0; i < QUEUE_CAPACITY; i++) {
        int offset = (i - queue->front + QUEUE_CAPACITY) % QUEUE_CAPACITY;
        if (offset < queue->count) {
            printf("[%3d]", queue->items[i]);
        } else {
            printf("[ --]");
        }
    }
    printf("\n");

    print_marker(queue->front, "front");
    print_marker(queue->rear, "rear (next free)");
    printf("front = %d   rear = %d   count = %d/%d\n",
           queue->front, queue->rear, queue->count, QUEUE_CAPACITY);
}
