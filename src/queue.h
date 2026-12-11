#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* Number of slots in the circular queue's backing array. */
#define QUEUE_CAPACITY 4

/* Circular queue with front at the oldest value and rear at the next free slot. */
typedef struct {
    int items[QUEUE_CAPACITY];
    int front;
    int rear;
    int count;
} Queue;

/* Sets an initially empty queue with front and rear at slot zero. */
void queue_init(Queue *queue);

/* Adds a value at the rear; returns false when the queue is full. */
bool queue_enqueue(Queue *queue, int value);

/* Removes the front value through out; returns false when empty. */
bool queue_dequeue(Queue *queue, int *out);

/* Copies the front value through out without removing it. */
bool queue_front(const Queue *queue, int *out);

/* Reports whether the queue holds no values. */
bool queue_is_empty(const Queue *queue);

/* Reports whether every slot is occupied. */
bool queue_is_full(const Queue *queue);

/* Prints slots, indices, front/rear markers and the current counters. */
void queue_display(const Queue *queue);

#endif /* QUEUE_H */
