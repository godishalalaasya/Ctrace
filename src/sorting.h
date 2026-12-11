#ifndef SORTING_H
#define SORTING_H

#include <stdbool.h>

/* Counters collected during one sorting run. */
typedef struct {
    long comparisons;
    long swaps;
} SortStats;

/* Controls whether a run prints steps and whether it waits between them. */
typedef struct {
    bool animate;
    bool verbose;
} SortOptions;

/* Sorts with bubble sort, printing passes when verbose is set. */
void sort_bubble(int *arr, int count, const SortOptions *options,
                 SortStats *stats);

/* Sorts with selection sort, printing passes when verbose is set. */
void sort_selection(int *arr, int count, const SortOptions *options,
                    SortStats *stats);

/* Sorts with insertion sort, printing passes when verbose is set. */
void sort_insertion(int *arr, int count, const SortOptions *options,
                    SortStats *stats);

#endif /* SORTING_H */
