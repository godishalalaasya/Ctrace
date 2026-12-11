# C Trace

**See every step. Understand every structure.**

C Trace is a menu-driven Data Structures and Algorithms visualizer, written in pure C (C11), that shows how classic data structures and algorithms work by printing every step to the terminal. After each operation you see the exact state of the structure: what was compared, what was swapped, where the pointers moved.

> **Build status:** complete. All data structures, algorithms, menus, input validation and documentation are in place. See the [Status](#status) table and [Roadmap](#roadmap).

## Status

| # | Phase                | Status         |
|---|----------------------|----------------|
| 1 | Setup                | ✅ DONE        |
| 2 | Stack                | ✅ DONE        |
| 3 | Circular queue       | ✅ DONE        |
| 4 | Singly linked list   | ✅ DONE        |
| 5 | Basic sorting        | ✅ DONE        |
| 6 | Advanced sorting     | ✅ DONE        |
| 7 | Searching            | ✅ DONE        |
| 8 | Quality pass         | ✅ DONE        |
| 9 | Documentation        | ✅ DONE        |

## Why this project exists

Data structures are easiest to learn when you can watch them change. Textbook diagrams are static, and debuggers are noisy. C Trace aims to sit in between: a small, readable C codebase that narrates what it is doing, written to show the fundamentals (pointers, structs, `malloc`/`free`) rather than hide them.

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

The build is warning-free with these flags:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11
```

## Project structure

```
Ctrace/
├── practice/             # standalone beginner C exercises
├── src/
│   ├── main.c            # main menu and sub-menus
│   ├── stack.c / .h      # array-based stack
│   ├── queue.c / .h      # circular queue
│   ├── linkedlist.c / .h # singly linked list
│   ├── sorting.c / .h    # all sorting algorithms
│   ├── searching.c / .h  # linear and binary search
│   ├── utils.c / .h      # input helpers, colors, delay, array printing
├── Makefile
├── README.md
├── LICENSE
└── .gitignore
```

## Main menu

```
=== C Trace ===
Animation: OFF

1. Stack
2. Queue
3. Linked List
4. Sorting
5. Searching
6. Toggle animation (on/off)
7. Exit
```

Options 1–5 each open a sub-menu and return here when finished. Option 6 toggles the animation delay, and option 7 exits.

## Example output

Captured from real sessions. Repeated menu prompts are trimmed and ANSI color escapes are removed; in a terminal, compared and swapped values are highlighted.

### Stack

```
Value: push(10)
[10] <- top

Value: push(20)
[10 | 20] <- top

Value: push(30)
[10 | 20 | 30] <- top

pop() -> 30
[10 | 20] <- top
```

### Queue

```
dequeue() -> 10
index :    0    1    2    3
slots : [ --][ 20][ 30][ --]
                ^ front
                          ^ rear (next free)
front = 1   rear = 3   count = 2/4

Value: enqueue(40)
index :    0    1    2    3
slots : [ --][ 20][ 30][ 40]
                ^ front
           ^ rear (next free)
front = 1   rear = 0   count = 3/4
```

### Linked list

```
Value: insert_head(5)
5 -> NULL

Value: insert_tail(10)
5 -> 10 -> NULL

Value: insert_tail(20)
5 -> 10 -> 20 -> NULL

reverse()
20 -> 10 -> 5 -> NULL
```

### Sorting (bubble sort)

```
Original array: [5, 3, 8, 1]

Bubble sort
Pass 1: compare 5 > 3 -> swap
[3, 5, 8, 1]
Pass 1: compare 5 <= 8 -> no swap
[3, 5, 8, 1]
Pass 1: compare 8 > 1 -> swap
[3, 5, 1, 8]
Pass 1 complete: [3, 5, 1, 8]
Pass 2: compare 3 <= 5 -> no swap
[3, 5, 1, 8]
Pass 2: compare 5 > 1 -> swap
[3, 1, 5, 8]
Pass 2 complete: [3, 1, 5, 8]
Pass 3: compare 3 > 1 -> swap
[1, 3, 5, 8]
Pass 3 complete: [1, 3, 5, 8]

Comparisons: 6   Swaps: 4
Sorted array: [1, 3, 5, 8]
```

### Compare all algorithms

```
Algorithm        Comparisons   Swaps
--------------------------------------
Bubble sort                6       4
Selection sort             6       2
Insertion sort             5       4
Merge sort                 5       -
Quick sort                 5       2
```

Merge sort reports `-` for swaps because it arranges values in a temporary buffer instead of swapping pairs. Its comparisons are counted normally.

### Searching (binary search)

```
Array: [2, 5, 8, 12, 15, 23, 27, 31, 42, 50]
Target value: Binary search for 23
Step 1: low=0 mid=4 high=9 -> arr[4] = 15 < 23, search right
Step 2: low=5 mid=7 high=9 -> arr[7] = 31 > 23, search left
Step 3: low=5 mid=5 high=6 -> arr[5] = 23 == 23 -> found
Found 23 at index 5. Steps taken: 3
```

## Complexity

### Sorting

| Algorithm      | Best       | Average    | Worst      | Space    | Stable |
|----------------|------------|------------|------------|----------|--------|
| Bubble sort    | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    |
| Selection sort | O(n²)      | O(n²)      | O(n²)      | O(1)     | No     |
| Insertion sort | O(n)       | O(n²)      | O(n²)      | O(1)     | Yes    |
| Merge sort     | O(n log n) | O(n log n) | O(n log n) | O(n)     | Yes    |
| Quick sort     | O(n log n) | O(n log n) | O(n²)      | O(log n)* | No    |

Bubble sort reaches O(n) in the best case only if it stops early when a pass makes no swaps.

\* Quick sort recurses only into the smaller partition and loops over the larger one, so stack depth stays O(log n) in the worst case.

### Searching

| Algorithm     | Best | Average  | Worst    | Space | Requires sorted input |
|---------------|------|----------|----------|-------|-----------------------|
| Linear search | O(1) | O(n)     | O(n)     | O(1)  | No                    |
| Binary search | O(1) | O(log n) | O(log n) | O(1)  | Yes                   |

### Data structure operations

| Structure              | Operation                   | Time | Extra space |
|------------------------|-----------------------------|------|-------|
| Stack (array)          | push / pop / peek           | O(1) | O(1)  |
| Circular queue (array) | enqueue / dequeue / front   | O(1) | O(1)  |
| Singly linked list     | insert at head              | O(1) | O(1)  |
| Singly linked list     | insert at tail              | O(n) | O(1)  |
| Singly linked list     | insert / delete at position | O(n) | O(1)  |
| Singly linked list     | delete by value, search     | O(n) | O(1)  |
| Singly linked list     | reverse                     | O(n) | O(1)  |

## Testing

Verified on 2026-12-11 with `gcc 16.2.1` on Linux. The full build was compiled with:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
```

No warnings and no errors were produced.

Memory safety was checked with AddressSanitizer and LeakSanitizer, using a scripted session that exercised the stack, queue, linked list (including `free`), every sorting algorithm, the comparison table, and both searches. Both sanitizers reported zero errors and zero leaks.

`valgrind` is not installed on the test machine, and a portable copy could not start because the system `glibc` lacks matching debug symbols. The `make valgrind` target is present and ready, but it could not be executed here. This is the only unverified item in the quality checklist.

| Test | Result |
|------|--------|
| Empty stack: pop, peek, status | Underflow and empty messages; no crash |
| Empty queue: dequeue, front, status | Underflow and empty messages; no crash |
| Empty list: delete, search, reverse, display | Empty-list messages and `NULL`; no crash |
| Non-numeric input (`abc`, `xyz`) | Rejected, prompt repeated |
| Empty input line | Rejected, prompt repeated |
| Out-of-range input (`-1000`, `1000`) | Rejected, prompt repeated |
| Boundary values `-999` and `999` | Accepted, pushed and popped correctly |
| 300-character input line | Discarded safely and rejected; next valid value accepted |
| Array of size 1: every sort | All comparisons/swaps zero; array unchanged |
| Array of size 1: linear and binary search | Found at index 0 in one step |
| Duplicate values `[5, 2, 5, 2, 5]` | Every sort produced `[2, 2, 5, 5, 5]` |
| Queue wrap-around | Rear wrapped from 3 to 0 after dequeue/enqueue; order preserved |
| Binary search on unsorted input | Warned, offered to sort; accept sorted and searched, decline cancelled |
| Linked list allocation/free cycle | LeakSanitizer reported zero leaks |
| End of input at any menu | Clean exit; pending list nodes still freed, zero leaks |

## Roadmap

### Setup
- [x] Project structure and Makefile
- [x] Utility functions (input validation, ANSI colors, delay)
- [x] Main menu skeleton

### Data Structures
- [x] Stack
- [x] Circular queue
- [x] Singly linked list

### Algorithms
- [x] Bubble, selection, insertion sort
- [x] Merge sort, quick sort
- [x] Linear search, binary search
- [x] Algorithm comparison table

### Visualization
- [x] Step-by-step output for every operation
- [x] ANSI color highlighting
- [x] Comparison/swap counters
- [x] Optional animation delay

### Quality
- [x] Zero compiler warnings
- [x] Zero memory leaks
- [x] Input validation everywhere

### Stretch goals (not part of the current build)
- [ ] Doubly linked list
- [ ] Binary search tree
- [ ] Heap sort
- [ ] Unit tests

## Learning goals

- How pointers actually connect nodes, and why `reverse` is mostly about careful pointer ordering
- Why every `malloc` needs a return check and a matching `free`
- How a circular queue uses modular arithmetic to reuse space
- The real cost differences between O(n²) and O(n log n) sorts, seen through counters rather than formulas
- Why binary search silently fails on unsorted data
- How to read user input safely with `fgets` and `strtol` instead of `scanf`

---

## License

Released under the [MIT License](LICENSE).
