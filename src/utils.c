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
            printf("\nEnd of input reached. Exiting.\n");
            exit(EXIT_SUCCESS);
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
