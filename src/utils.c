/* Shared input, terminal, and array display helpers for C Trace. */

#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "utils.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#define INPUT_BUFFER_SIZE 128

/* Reads one line into buffer, discards any overflow, and reports EOF. */
static bool read_input_line(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (!feof(stdin)) {
        int character;
        while ((character = getchar()) != '\n' && character != EOF) {
            /* Discard the remainder of a line that did not fit. */
        }
    }

    return true;
}

/* Prompts repeatedly until a valid whole number in range is supplied. */
int get_int(const char *prompt, int min, int max)
{
    char buffer[INPUT_BUFFER_SIZE];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!read_input_line(buffer, sizeof buffer)) {
            /* Return a deterministic value so callers can check feof(stdin). */
            return min;
        }

        errno = 0;
        char *end = NULL;
        long value = strtol(buffer, &end, 10);
        bool valid = (end != buffer);

        /* Reject anything except trailing whitespace after the number. */
        while (valid && *end != '\0') {
            if (*end != ' ' && *end != '\t' && *end != '\r') {
                valid = false;
                break;
            }
            end++;
        }

        if (!valid || errno == ERANGE || value < min || value > max) {
            printf("Invalid input. Enter a whole number between %d and %d.\n",
                   min, max);
            continue;
        }

        return (int)value;
    }
}

/* Clears the terminal with ANSI escape codes, or cls on Windows. */
void clear_screen(void)
{
#ifdef _WIN32
    (void)system("cls");
#else
    const char *term = getenv("TERM");
    if (term == NULL || strcmp(term, "dumb") == 0) {
        return;
    }
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

/* Waits for the configured animation delay when animation is enabled. */
void delay_step(bool animation_enabled)
{
    if (!animation_enabled) {
        return;
    }

#ifdef _WIN32
    Sleep(ANIMATION_DELAY_MS);
#else
    struct timespec request;
    request.tv_sec = ANIMATION_DELAY_MS / 1000;
    request.tv_nsec = (long)(ANIMATION_DELAY_MS % 1000) * 1000000L;
    (void)nanosleep(&request, NULL);
#endif
}

/* Prints an integer array in a compact bracketed form. */
void print_array(const int *arr, int count)
{
    printf("[");
    for (int i = 0; i < count; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%d", arr[i]);
    }
    printf("]\n");
}

/* Collects a manual array or fills one with values from a chosen range. */
bool read_array(int *arr, int *count)
{
    printf("\nInput method:\n");
    printf("1. Manual input\n");
    printf("2. Random generation\n");
    printf("0. Cancel\n");

    int method = get_int("Choose: ", 0, 2);
    if (feof(stdin) || method == 0) {
        return false;
    }

    char prompt[64];
    snprintf(prompt, sizeof prompt, "Array size (1-%d): ", ARRAY_MAX);
    int size = get_int(prompt, 1, ARRAY_MAX);
    if (feof(stdin)) {
        return false;
    }

    if (method == 1) {
        for (int i = 0; i < size; i++) {
            snprintf(prompt, sizeof prompt, "Element %d: ", i + 1);
            arr[i] = get_int(prompt, VALUE_MIN, VALUE_MAX);
            if (feof(stdin)) {
                return false;
            }
        }
    } else {
        int low = get_int("Minimum value: ", VALUE_MIN, VALUE_MAX);
        if (feof(stdin)) {
            return false;
        }
        int high = get_int("Maximum value: ", low, VALUE_MAX);
        if (feof(stdin)) {
            return false;
        }
        int span = high - low + 1;
        for (int i = 0; i < size; i++) {
            arr[i] = low + rand() % span;
        }
    }

    *count = size;
    return true;
}

/* Colors the two selected slots, which may be -1 to skip highlighting. */
void print_array_colored(const int *arr, int count, int index_a, int index_b,
                         const char *color_a, const char *color_b)
{
    printf("[");
    for (int i = 0; i < count; i++) {
        const char *color = NULL;
        if (i == index_a) {
            color = color_a;
        }
        if (i == index_b) {
            color = color_b;
        }

        if (i > 0) {
            printf(", ");
        }
        if (color != NULL) {
            printf("%s", color);
        }
        printf("%d", arr[i]);
        if (color != NULL) {
            printf("%s", COLOR_RESET);
        }
    }
    printf("]\n");
}

/* Colors every slot inside an inclusive range for merge and partition steps. */
void print_array_range(const int *arr, int count, int start, int end,
                       const char *color)
{
    printf("[");
    for (int i = 0; i < count; i++) {
        bool highlighted = (i >= start && i <= end);

        if (i > 0) {
            printf(", ");
        }
        if (highlighted) {
            printf("%s", color);
        }
        printf("%d", arr[i]);
        if (highlighted) {
            printf("%s", COLOR_RESET);
        }
    }
    printf("]\n");
}
