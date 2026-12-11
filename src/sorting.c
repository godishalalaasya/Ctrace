/* Bubble, selection and insertion sort with step-by-step output. */

#include "sorting.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
static void print_stats(const SortStats *stats, bool show_swaps)
{
    printf("\n%sComparisons: %ld   Swaps: ", COLOR_BOLD, stats->comparisons);
    if (show_swaps) {
        printf("%ld", stats->swaps);
    } else {
        printf("-");
    }
    printf("%s\n", COLOR_RESET);
}

/* Sorts by repeatedly swapping out-of-order neighbors. */
void sort_bubble(int *arr, int count, const SortOptions *options,
                 SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats, true);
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
        print_stats(stats, true);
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
            print_stats(stats, true);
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
        print_stats(stats, true);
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
            print_stats(stats, true);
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
        print_stats(stats, true);
    }
}

/* Merges two adjacent sorted ranges copied into temp back into arr. */
static void merge_halves(int *arr, int *temp, int left, int middle, int right,
                         int count, const SortOptions *options,
                         SortStats *stats)
{
    for (int i = left; i <= right; i++) {
        temp[i] = arr[i];
    }

    int left_index = left;
    int right_index = middle + 1;
    int target = left;

    while (left_index <= middle && right_index <= right) {
        stats->comparisons++;
        if (options->verbose) {
            int take = (temp[left_index] <= temp[right_index])
                           ? temp[left_index]
                           : temp[right_index];
            printf("  compare %d and %d -> take %d\n",
                   temp[left_index], temp[right_index], take);
        }

        if (temp[left_index] <= temp[right_index]) {
            arr[target++] = temp[left_index++];
        } else {
            arr[target++] = temp[right_index++];
        }
        step_delay(options);
    }

    while (left_index <= middle) {
        arr[target++] = temp[left_index++];
    }
    while (right_index <= right) {
        arr[target++] = temp[right_index++];
    }

    if (options->verbose) {
        printf("  merged [%d..%d]: ", left, right);
        print_array_range(arr, count, left, right, COLOR_GREEN);
    }
}

/* Splits a range in half, sorts each half, then merges them. */
static void merge_recursive(int *arr, int *temp, int left, int right,
                            int count, const SortOptions *options,
                            SortStats *stats)
{
    if (left >= right) {
        return;
    }

    int middle = left + (right - left) / 2;
    if (options->verbose) {
        printf("Split [%d..%d] -> [%d..%d] and [%d..%d]\n",
               left, right, left, middle, middle + 1, right);
    }

    merge_recursive(arr, temp, left, middle, count, options, stats);
    merge_recursive(arr, temp, middle + 1, right, count, options, stats);
    merge_halves(arr, temp, left, middle, right, count, options, stats);
}

/* Allocates the merge buffer and starts the recursive sort. */
void sort_merge(int *arr, int count, const SortOptions *options,
                SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats, false);
        }
        return;
    }

    int *temp = malloc((size_t)count * sizeof *temp);
    if (temp == NULL) {
        printf("Memory allocation failed; merge sort aborted.\n");
        return;
    }

    merge_recursive(arr, temp, 0, count - 1, count, options, stats);
    free(temp);

    if (options->verbose) {
        print_stats(stats, false);
    }
}

/* Partitions around the final element and returns the pivot's index. */
static int partition(int *arr, int low, int high, int count,
                     const SortOptions *options, SortStats *stats)
{
    int pivot = arr[high];
    int boundary = low - 1;

    if (options->verbose) {
        printf("Pivot: arr[%d] = %d\n", high, pivot);
    }

    for (int index = low; index < high; index++) {
        stats->comparisons++;
        if (options->verbose) {
            printf("  compare arr[%d] = %d with pivot %d -> %s\n",
                   index, arr[index], pivot,
                   arr[index] <= pivot ? "left" : "right");
            print_array_colored(arr, count, index, high,
                                COLOR_YELLOW, COLOR_MAGENTA);
        }

        if (arr[index] <= pivot) {
            boundary++;
            if (boundary != index) {
                swap(&arr[boundary], &arr[index]);
                stats->swaps++;
                if (options->verbose) {
                    printf("  move %d into the left partition\n",
                           arr[boundary]);
                    print_array_colored(arr, count, boundary, index,
                                        COLOR_GREEN, COLOR_GREEN);
                }
            }
        }
        step_delay(options);
    }

    if (boundary + 1 != high) {
        swap(&arr[boundary + 1], &arr[high]);
        stats->swaps++;
    }

    if (options->verbose) {
        printf("  place pivot %d at index %d\n", pivot, boundary + 1);
        print_array_colored(arr, count, boundary + 1, -1,
                            COLOR_MAGENTA, COLOR_MAGENTA);
    }

    return boundary + 1;
}

/* Recurses into the smaller partition and loops over the larger one. */
static void quick_recursive(int *arr, int low, int high, int count,
                            const SortOptions *options, SortStats *stats)
{
    while (low < high) {
        int pivot_index = partition(arr, low, high, count, options, stats);

        if (options->verbose) {
            printf("Partition [%d..%d] -> pivot %d at index %d; "
                   "left [%d..%d], right [%d..%d]\n",
                   low, high, arr[pivot_index], pivot_index,
                   low, pivot_index - 1, pivot_index + 1, high);
        }

        if (pivot_index - low < high - pivot_index) {
            quick_recursive(arr, low, pivot_index - 1, count, options, stats);
            low = pivot_index + 1;
        } else {
            quick_recursive(arr, pivot_index + 1, high, count, options, stats);
            high = pivot_index - 1;
        }
    }
}

/* Starts quick sort and prints its counters. */
void sort_quick(int *arr, int count, const SortOptions *options,
                SortStats *stats)
{
    stats->comparisons = 0;
    stats->swaps = 0;

    if (count <= 1) {
        if (options->verbose) {
            print_stats(stats, true);
        }
        return;
    }

    quick_recursive(arr, 0, count - 1, count, options, stats);

    if (options->verbose) {
        print_stats(stats, true);
    }
}

/* Runs every algorithm on its own copy and prints one comparison table. */
void sort_compare_all(const int *arr, int count)
{
    typedef struct {
        const char *name;
        void (*run)(int *, int, const SortOptions *, SortStats *);
        bool show_swaps;
    } AlgorithmEntry;

    static const AlgorithmEntry algorithms[] = {
        { "Bubble sort", sort_bubble, true },
        { "Selection sort", sort_selection, true },
        { "Insertion sort", sort_insertion, true },
        { "Merge sort", sort_merge, false },
        { "Quick sort", sort_quick, true },
    };

    if (count <= 0) {
        return;
    }

    int *work = malloc((size_t)count * sizeof *work);
    if (work == NULL) {
        printf("Memory allocation failed; comparison aborted.\n");
        return;
    }

    printf("\n%-16s %11s %7s\n", "Algorithm", "Comparisons", "Swaps");
    printf("--------------------------------------\n");

    size_t algorithm_count = sizeof algorithms / sizeof algorithms[0];
    for (size_t i = 0; i < algorithm_count; i++) {
        memcpy(work, arr, (size_t)count * sizeof *work);

        SortStats stats = { 0, 0 };
        SortOptions options = { .animate = false, .verbose = false };
        algorithms[i].run(work, count, &options, &stats);

        if (algorithms[i].show_swaps) {
            printf("%-16s %11ld %7ld\n", algorithms[i].name,
                   stats.comparisons, stats.swaps);
        } else {
            printf("%-16s %11ld %7s\n", algorithms[i].name,
                   stats.comparisons, "-");
        }
    }

    free(work);
}
