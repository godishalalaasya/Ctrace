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

/* Sorts with recursive merge sort, printing splits and merges when verbose. */
void sort_merge(int *arr, int count, const SortOptions *options,
                SortStats *stats);

/* Sorts with recursive quick sort, printing pivots and partitions. */
void sort_quick(int *arr, int count, const SortOptions *options,
                SortStats *stats);

/* Runs every sort on copies of one array and prints the counters table. */
void sort_compare_all(const int *arr, int count);

#endif /* SORTING_H */
