/* Bubble, selection and insertion sort with step-by-step output. */

#include "sorting.h"

#include <stdio.h>

#include "utils.h"

/* Exchanges two integers through their addresses. */
static void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

/* Sleeps only for visible, animated runs. */
static void step_delay(const SortOptions *options)
{
    if (options->animate && options->verbose) {
        delay_step(true);
    }
}

/* Prints the comparison and swap totals for one run. */
static void print_stats(const SortStats *stats)
{
    printf("\n%sComparisons: %ld   Swaps: %ld%s\n",
           COLOR_BOLD, stats->comparisons, stats->swaps, COLOR_RESET);
}

/* Sorts by repeatedly swapping out-of-order neighbors. */
void sort_bubble(int *arr, int count, const SortOptions *options,
                 SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats);
        }
        return;
    }

    for (int pass = 0; pass < count - 1; pass++) {
        bool swapped = false;

        for (int i = 0; i < count - 1 - pass; i++) {
            int left = arr[i];
            int right = arr[i + 1];
            stats->comparisons++;

            if (left > right) {
                swap(&arr[i], &arr[i + 1]);
                stats->swaps++;
                swapped = true;
                if (options->verbose) {
                    printf("Pass %d: compare %d > %d -> swap\n",
                           pass + 1, left, right);
                    print_array_colored(arr, count, i, i + 1,
                                        COLOR_GREEN, COLOR_GREEN);
                }
            } else if (options->verbose) {
                printf("Pass %d: compare %d <= %d -> no swap\n",
                       pass + 1, left, right);
                print_array_colored(arr, count, i, i + 1,
                                    COLOR_YELLOW, COLOR_YELLOW);
            }
            step_delay(options);
        }

        if (options->verbose) {
            printf("Pass %d complete: ", pass + 1);
            print_array(arr, count);
        }

        if (!swapped) {
            break;
        }
    }

    if (options->verbose) {
        print_stats(stats);
    }
}

/* Sorts by repeatedly placing the smallest remaining value in front. */
void sort_selection(int *arr, int count, const SortOptions *options,
                    SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats);
        }
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        int minimum = i;

        for (int j = i + 1; j < count; j++) {
            stats->comparisons++;
            if (options->verbose) {
                printf("Pass %d: compare %d with current minimum %d\n",
                       i + 1, arr[j], arr[minimum]);
                print_array_colored(arr, count, j, minimum,
                                    COLOR_YELLOW, COLOR_YELLOW);
            }
            if (arr[j] < arr[minimum]) {
                minimum = j;
            }
            step_delay(options);
        }

        if (minimum != i) {
            swap(&arr[i], &arr[minimum]);
            stats->swaps++;
            if (options->verbose) {
                printf("Pass %d: swap into position %d\n", i + 1, i);
                print_array_colored(arr, count, i, minimum,
                                    COLOR_GREEN, COLOR_GREEN);
            }
        } else if (options->verbose) {
            printf("Pass %d: no swap needed\n", i + 1);
        }

        if (options->verbose) {
            printf("Pass %d complete: ", i + 1);
            print_array(arr, count);
        }
    }

    if (options->verbose) {
        print_stats(stats);
    }
}

/* Sorts by moving each new value left until it is in order. */
void sort_insertion(int *arr, int count, const SortOptions *options,
                    SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats);
        }
        return;
    }

    for (int i = 1; i < count; i++) {
        int j = i;

        while (j > 0) {
            int left = arr[j - 1];
            int right = arr[j];
            stats->comparisons++;

            if (left <= right) {
                if (options->verbose) {
                    printf("Pass %d: compare %d <= %d -> stop\n",
                           i, left, right);
                    print_array_colored(arr, count, j - 1, j,
                                        COLOR_YELLOW, COLOR_YELLOW);
                }
                step_delay(options);
                break;
            }

            swap(&arr[j - 1], &arr[j]);
            stats->swaps++;
            if (options->verbose) {
                printf("Pass %d: compare %d > %d -> swap\n",
                       i, left, right);
                print_array_colored(arr, count, j - 1, j,
                                    COLOR_GREEN, COLOR_GREEN);
            }
            step_delay(options);
            j--;
        }

        if (options->verbose) {
            printf("Pass %d complete: ", i);
            print_array(arr, count);
        }
    }

    if (options->verbose) {
        print_stats(stats);
    }
}
