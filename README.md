# Ctrace
A menu-driven Data Structures and Algorithms visualizer built in pure C (C11). Demonstrates how data structures and algorithms work through step-by-step terminal execution, operation tracing, and clear output.
# C Trace

**See every step. Understand every structure.**

C Trace is a menu-driven command-line program, written in pure C (C11), that shows how classic data structures and algorithms work by printing every step to the terminal. After each operation you see the exact state of the structure: what was compared, what was swapped, where the pointers moved.

> **Build status:** see the [Development Plan](#development-plan) at the bottom of this file. Items are ticked only when fully done and verified.

## Why this project exists

Data structures are easiest to learn when you can watch them change. Textbook diagrams are static, and debuggers are noisy. C Trace sits in between: a small, readable C codebase that narrates what it is doing, written to show the fundamentals (pointers, structs, `malloc`/`free`) rather than hide them.

## Features

- **Stack** (array-based): push, pop, peek, is_empty, is_full, display
- **Circular queue**: enqueue, dequeue, front, is_empty, is_full, display with front/rear markers and indices
- **Singly linked list**: insert at head/tail/position, delete by value/position, search, reverse, display
- **Sorting**: bubble, selection, insertion, merge, quick, each with per-step highlighting
- **Searching**: linear and binary, with step-by-step output
- **Compare all algorithms**: runs every sort on the same array and prints a summary table
- **Comparison and swap counters** for every sort
- **ANSI color highlighting** of compared and swapped elements
- **Optional animation delay**, toggled from the main menu
- **Robust input handling**: non-numeric, out-of-range and empty-structure cases never crash the program

## Build and run

Requirements: `gcc` (or any C11 compiler) and `make`. `valgrind` is optional.

```bash
make            # build the program
make run        # build and run
make debug      # build with debug symbols, no optimization
make valgrind   # run under valgrind to check for memory leaks
make clean      # remove build artifacts
```

The code compiles with zero warnings under:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11
```

## Project structure

```
c-trace/
├── src/
│   ├── main.c            # main menu and sub-menus
│   ├── stack.c / .h      # array-based stack
│   ├── queue.c / .h      # circular queue
│   ├── linkedlist.c / .h # singly linked list
│   ├── sorting.c / .h    # all sorting algorithms
│   ├── searching.c / .h  # linear and binary search
│   └── utils.c / .h      # input helpers, colors, delay, array printing
├── Makefile
├── README.md
├── LICENSE
└── .gitignore
```

## Main menu

```
=== C Trace ===
1. Stack
2. Queue
3. Linked List
4. Sorting
5. Searching
6. Toggle animation (on/off)
7. Exit
```

Each option opens a sub-menu and returns here when finished.

## Example output

> Colors appear in the terminal; here highlighted elements are marked with `*`.

### Stack

```
push(30)
[10 | 20 | 30] <- top

pop() -> 30
[10 | 20] <- top
```

### Queue

```
enqueue(40)
index:  0    1    2    3
       [10 | 20 | 30 | 40]
        ^front         ^rear
```

### Linked list

```
insert_head(5)
5 -> 10 -> 20 -> NULL

reverse()
20 -> 10 -> 5 -> NULL
```

### Sorting (bubble sort)

```
Pass 1: [ *5*, *3*, 8, 1 ]  compare 5 > 3 -> swap
Pass 1: [ 3, *5*, *8*, 1 ]  compare 5 < 8 -> no swap
...
Comparisons: 6   Swaps: 4
```

### Compare all algorithms

```
Algorithm        Comparisons   Swaps
Bubble sort               45      22
Selection sort            45       8
Insertion sort            30      22
Merge sort                23       -
Quick sort                27      11
```

### Searching (binary search)

```
Step 1: low=0 mid=4 high=9  -> 42 > 23, search left
Step 2: low=0 mid=1 high=3  -> 15 < 23, search right
Step 3: low=2 mid=2 high=3  -> found at index 2
Steps taken: 3
```

## Complexity

### Sorting

| Algorithm      | Best       | Average    | Worst      | Space    | Stable |
|----------------|------------|------------|------------|----------|--------|
| Bubble sort    | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    |
| Selection sort | O(n²)      | O(n²)      | O(n²)      | O(1)     | No     |
| Insertion sort | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    |
| Merge sort     | O(n log n) | O(n log n) | O(n log n) | O(n)     | Yes    |
| Quick sort     | O(n log n) | O(n log n) | O(n²)      | O(log n) | No     |

### Searching

| Algorithm     | Best | Average  | Worst    | Space | Requires sorted input |
|---------------|------|----------|----------|-------|-----------------------|
| Linear search | O(1) | O(n)     | O(n)     | O(1)  | No                    |
| Binary search | O(1) | O(log n) | O(log n) | O(1)  | Yes                   |

### Data structure operations

| Structure              | Operation                   | Time | Space |
|------------------------|-----------------------------|------|-------|
| Stack (array)          | push / pop / peek           | O(1) | O(n)  |
| Circular queue (array) | enqueue / dequeue / front   | O(1) | O(n)  |
| Singly linked list     | insert at head              | O(1) | O(n)  |
| Singly linked list     | insert at tail              | O(n) | O(n)  |
| Singly linked list     | insert / delete at position| O(n) | O(n)  |
| Singly linked list     | delete by value, search     | O(n) | O(n)  |
| Singly linked list     | reverse                     | O(n) | O(1)  |

## Roadmap

### Setup
- [ ] Project structure and Makefile
- [ ] Utility functions (input validation, ANSI colors, delay)
- [ ] Main menu skeleton

### Data Structures
- [ ] Stack
- [ ] Circular queue
- [ ] Singly linked list

### Algorithms
- [ ] Bubble, selection, insertion sort
- [ ] Merge sort, quick sort
- [ ] Linear search, binary search
- [ ] Algorithm comparison table

### Visualization
- [ ] Step-by-step output for every operation
- [ ] ANSI color highlighting
- [ ] Comparison/swap counters
- [ ] Optional animation delay

### Quality
- [ ] Zero compiler warnings
- [ ] Zero memory leaks
- [ ] Input validation everywhere

### Stretch goals (not part of the current build)
- [ ] Doubly linked list
- [ ] Binary search tree
- [ ] Heap sort
- [ ] Unit tests

## What I learned

- How pointers actually connect nodes, and why `reverse` is mostly about careful pointer ordering
- Why every `malloc` needs a return check and a matching `free`
- How a circular queue uses modular arithmetic to reuse space
- The real cost differences between O(n²) and O(n log n) sorts, seen through counters rather than formulas
- Why binary search silently fails on unsorted data
- How to read user input safely with `fgets` and `strtol` instead of `scanf`

---

# Development Plan

This section is the full build specification and the single source of truth for progress. **Read all of it, then build the entire project in one go**, working through the phases in order. Do not stop to ask for approval between phases. Ask only if something is truly ambiguous.

## How to report progress

1. Keep the **Status Dashboard** up to date. Change `[ ]` to `[x]` only when an item is fully done **and tested**, never earlier.
2. Status markers:
   - `⬜ NOT STARTED`
   - `🟡 IN PROGRESS`
   - `✅ DONE`
   - `❌ BLOCKED` (add a one-line reason)
3. A phase is `✅ DONE` only when every checkbox in it is ticked and the project compiles with zero warnings.
4. After each phase, print the updated dashboard.
5. If an item could not be verified, leave it unticked and say why.

## Status Dashboard

| #  | Phase                | Status         |
|----|----------------------|----------------|
| 1  | Setup                | ⬜ NOT STARTED |
| 2  | Stack                | ⬜ NOT STARTED |
| 3  | Circular queue       | ⬜ NOT STARTED |
| 4  | Singly linked list   | ⬜ NOT STARTED |
| 5  | Basic sorting        | ⬜ NOT STARTED |
| 6  | Advanced sorting     | ⬜ NOT STARTED |
| 7  | Searching            | ⬜ NOT STARTED |
| 8  | Quality pass         | ⬜ NOT STARTED |
| 9  | Documentation        | ⬜ NOT STARTED |

## Constraints (apply to every phase)

- C11, standard library only, no external dependencies.
- Must compile with **zero warnings**: `gcc -Wall -Wextra -Wpedantic -std=c11`
- No memory leaks (verify with valgrind if available).
- Check every `malloc` return value and handle failure.
- Validate all user input (non-numeric, out-of-range, empty structures) without crashing. **Never use `scanf` directly for numbers**; use a safe helper built on `fgets` + `strtol`.
- Each module has its own `.c`/`.h` with include guards.
- Naming: `snake_case`, prefixed by module (`stack_push`, `queue_enqueue`, `list_insert_head`, `sort_bubble`, `search_binary`).
- Avoid global mutable state; pass structs by pointer.
- Every function gets a short comment. Explain non-obvious pointer logic.
- Do not add features that are not listed here.
- The project is named **C Trace** everywhere (menu title, comments, binary `c_trace`).
- Do not mention any AI tool, assistant, agent or code generator anywhere: not in this README, code comments, file headers or commit messages. No "generated by" or "co-authored by" lines.

## Phases

### Phase 1: Setup
- [ ] Project skeleton with the folder structure shown in [Project structure](#project-structure)
- [ ] `Makefile` with targets: `all`, `clean`, `run`, `debug`, `valgrind`
- [ ] `.gitignore` (binaries, `.o` files, build dirs)
- [ ] MIT `LICENSE`
- [ ] `utils.c/h`: `get_int` (prompt + min/max range)
- [ ] `utils.c/h`: `clear_screen`
- [ ] `utils.c/h`: ANSI color macros
- [ ] `utils.c/h`: portable delay helper that respects the animation toggle
- [ ] `utils.c/h`: `print_array` helper
- [ ] Main menu skeleton that builds and runs
- [ ] Compiles with zero warnings

### Phase 2: Stack (array-based)
- [ ] push, pop, peek, is_empty, is_full, display
- [ ] Display format: `[10 | 20 | 30] <- top`
- [ ] Stack shown after every operation
- [ ] Overflow and underflow handled with clear messages
- [ ] Stack sub-menu wired into the main menu
- [ ] Compiles with zero warnings

### Phase 3: Circular queue (array-based)
- [ ] enqueue, dequeue, front, is_empty, is_full
- [ ] Display with front/rear markers and indices
- [ ] Wrap-around verified (fill, dequeue, enqueue again)
- [ ] Overflow and underflow handled with clear messages
- [ ] Queue sub-menu wired into the main menu
- [ ] Compiles with zero warnings

### Phase 4: Singly linked list
- [ ] Insert at head, tail and position
- [ ] Delete by value and by position
- [ ] Search, reverse, display, `list_free`
- [ ] Display format: `10 -> 20 -> 30 -> NULL`
- [ ] Empty list and invalid positions handled
- [ ] All memory freed on exit
- [ ] Linked list sub-menu wired into the main menu
- [ ] Compiles with zero warnings

### Phase 5: Basic sorting
- [ ] Bubble, selection, insertion sort
- [ ] Array printed after each pass
- [ ] Compared and swapped elements highlighted in ANSI colors
- [ ] Comparison and swap counters, summary printed at the end
- [ ] User chooses manual input or random generation (set size and range)
- [ ] Compiles with zero warnings

### Phase 6: Advanced sorting
- [ ] Merge sort showing split and merge steps
- [ ] Quick sort showing pivot and partitions
- [ ] Same highlighting and counters as Phase 5
- [ ] "Compare all algorithms" option runs every sort on the **same** array
- [ ] Summary table of comparisons and swaps
- [ ] Compiles with zero warnings

### Phase 7: Searching
- [ ] Linear search with step-by-step output (index checked each step)
- [ ] Binary search showing low/mid/high each iteration
- [ ] Unsorted array detected for binary search: warn and offer to sort first
- [ ] Report found / not found and number of steps taken
- [ ] Compiles with zero warnings

### Phase 8: Quality pass
- [ ] Duplicated code removed
- [ ] Zero compiler warnings confirmed with the full flag set
- [ ] valgrind run with zero leaks confirmed (or clearly note that valgrind is unavailable)
- [ ] Edge case tested: empty structures
- [ ] Edge case tested: bad input (letters, empty line, out of range, very long line)
- [ ] Edge case tested: arrays of size 1
- [ ] Edge case tested: duplicate values
- [ ] Test results written up (what was tested, what happened)

### Phase 9: Documentation
- [ ] Replace the example outputs above with **real captured output** from the program
- [ ] Verify the complexity tables are correct
- [ ] Tick the [Roadmap](#roadmap) items that are actually complete
- [ ] Leave the stretch goals unticked (do **not** implement them)
- [ ] Keep this README's structure and wording otherwise

## Definition of Done

The task is complete **only if every line below is true**:

- [ ] All 9 phases show `✅ DONE` in the dashboard
- [ ] `make` builds with zero warnings under `-Wall -Wextra -Wpedantic -std=c11`
- [ ] `make run` launches the menu and every option works
- [ ] `make valgrind` reports zero leaks and zero errors
- [ ] No crash on any invalid input
- [ ] Every function has a comment
- [ ] No features beyond what is listed here
- [ ] This README is accurate and matches the real program output

## Final report

When finished, provide:

1. The final Status Dashboard, fully updated.
2. A summary of what was built, per phase.
3. The exact commands to build and run.
4. Known limitations (be honest; list anything unverified).
5. Suggested git commit messages, one per phase, in plain style.

---

## License

Released under the [MIT License](LICENSE).
