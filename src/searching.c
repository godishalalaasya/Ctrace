/* Linear and binary search with step-by-step tracing. */

#include "searching.h"

#include <stdio.h>

#include "utils.h"

/* Compares neighboring values to detect a sorted array. */
bool search_is_sorted(const int *arr, int count)
{
    for (int i = 1; i < count; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

/* Visits one array slot per step until the target appears. */
int search_linear(const int *arr, int count, int target)
{
    printf("%sLinear search for %d%s\n", COLOR_BOLD, target, COLOR_RESET);
    long steps = 0;

    for (int i = 0; i < count; i++) {
        steps++;
        printf("Step %ld: index %d -> %d\n", steps, i, arr[i]);

        if (arr[i] == target) {
            printf("%sFound %d at index %d. Steps taken: %ld%s\n",
                   COLOR_GREEN, target, i, steps, COLOR_RESET);
            return i;
        }
    }

    printf("%s%d not found. Steps taken: %ld%s\n",
           COLOR_RED, target, steps, COLOR_RESET);
    return -1;
}

/* Uses low/mid/high bounds to discard half of the remaining range. */
int search_binary(const int *arr, int count, int target)
{
    printf("%sBinary search for %d%s\n", COLOR_BOLD, target, COLOR_RESET);

    int low = 0;
    int high = count - 1;
    long steps = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        steps++;

        printf("Step %ld: low=%d mid=%d high=%d -> arr[%d] = %d",
               steps, low, mid, high, mid, arr[mid]);

        if (arr[mid] == target) {
            printf(" == %d -> found\n", target);
            printf("%sFound %d at index %d. Steps taken: %ld%s\n",
                   COLOR_GREEN, target, mid, steps, COLOR_RESET);
            return mid;
        }

        if (arr[mid] < target) {
            printf(" < %d, search right\n", target);
            low = mid + 1;
        } else {
            printf(" > %d, search left\n", target);
            high = mid - 1;
        }
    }

    printf("%s%d not found. Steps taken: %ld%s\n",
           COLOR_RED, target, steps, COLOR_RESET);
    return -1;
}
