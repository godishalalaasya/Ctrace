#ifndef SEARCHING_H
#define SEARCHING_H

#include <stdbool.h>

/* Reports whether an array is in non-decreasing order. */
bool search_is_sorted(const int *arr, int count);

/* Checks every slot in order and returns the target index, or -1. */
int search_linear(const int *arr, int count, int target);

/* Halves a sorted range each step and returns the target index, or -1. */
int search_binary(const int *arr, int count, int target);

#endif /* SEARCHING_H */
