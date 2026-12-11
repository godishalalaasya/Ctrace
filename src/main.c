/* C Trace: menu-driven data structures and algorithms visualizer. */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "utils.h"

/* Prints the top-level menu and the current animation state. */
static void print_main_menu(bool animation_enabled)
{
    printf("=== C Trace ===\n");
    printf("Animation: %s\n\n", animation_enabled ? "ON" : "OFF");
    printf("1. Stack\n");
    printf("2. Queue\n");
    printf("3. Linked List\n");
    printf("4. Sorting\n");
    printf("5. Searching\n");
    printf("6. Toggle animation (on/off)\n");
    printf("7. Exit\n");
}

/* Temporary placeholder used until each section is implemented. */
static void placeholder_menu(const char *name)
{
    printf("=== %s ===\n\n", name);
    printf("This section will be added in a later phase.\n\n");
    (void)get_int("Press 0 to return: ", 0, 0);
}

/* Runs the main menu loop until the user exits. */
int main(void)
{
    bool animation_enabled = false;

    srand((unsigned int)time(NULL));

    for (;;) {
        clear_screen();
        print_main_menu(animation_enabled);

        int choice = get_int("Select an option: ", 1, 7);
        switch (choice) {
        case 1:
            placeholder_menu("Stack");
            break;
        case 2:
            placeholder_menu("Queue");
            break;
        case 3:
            placeholder_menu("Linked List");
            break;
        case 4:
            placeholder_menu("Sorting");
            break;
        case 5:
            placeholder_menu("Searching");
            break;
        case 6:
            animation_enabled = !animation_enabled;
            break;
        case 7:
            clear_screen();
            printf("Goodbye.\n");
            return EXIT_SUCCESS;
        default:
            break;
        }
    }
}
