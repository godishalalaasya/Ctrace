#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

/* Maximum number of elements accepted by the sorting and searching tools. */
#define ARRAY_MAX 50

/* Accepted range for values entered into the visualizer. */
#define VALUE_MIN (-999)
#define VALUE_MAX 999

/* Delay used between animation steps, in milliseconds. */
#define ANIMATION_DELAY_MS 250

/* ANSI escape sequences used to highlight elements in the terminal. */
#define COLOR_RESET   "\033[0m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"

/* Prompts until a whole number in [min, max] is entered, then returns it.
   On end of input it returns min; callers can stop by checking feof(stdin). */
int get_int(const char *prompt, int min, int max);

/* Clears the terminal when it is an interactive display. */
void clear_screen(void);

/* Sleeps between animation steps when animation is enabled. */
void delay_step(bool animation_enabled);

/* Prints an integer array as [1, 2, 3] followed by a newline. */
void print_array(const int *arr, int count);

/* Prompts for manual or random array input; returns false if cancelled. */
bool read_array(int *arr, int *count);

/* Prints an array while coloring up to two selected indices. */
void print_array_colored(const int *arr, int count, int index_a, int index_b,
                         const char *color_a, const char *color_b);

/* Prints an array while coloring the inclusive range [start, end]. */
void print_array_range(const int *arr, int count, int start, int end,
                       const char *color);

#endif /* UTILS_H */
