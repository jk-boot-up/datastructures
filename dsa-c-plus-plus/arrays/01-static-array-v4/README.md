# Static Array in C++

**A week of temperatures in one block of memory: any day is reached in one step, but the block never grows.**

![Static Array](docs/images/structure.svg)

A static (fixed-capacity) array of any type: n elements in arr[0] to arr[n - 1], in one block of memory.

Reaching arr[i] is one step, because its address is computed: base + i x element size. Inserting or deleting in the middle shifts the elements after it. The capacity never changes.

Every operation that repeats is written recursively: deal with one element (or one half), then call the same function for the rest. The calls that wait keep a frame each on the call stack, so extra space is O(n) for a walk and O(log n) for binary search.

## The example

A week of daily temperatures, one numbered slot per day. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Numbers that have lost their days | temperatures: [21, 23, 19, 25, 24, 22, 20] |
| One array of whole readings | [Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C] |
| Which day was the hottest? | find_max() = index 3, Thu 25 C, after 6 comparisons |
| Which day was 24 degrees? | linear search: index 4 after 5 comparisons |
| A reading left out, and a reading that was wrong | insert_at(2) shifts 5, one call each |
| No room left | insert_at with 10 of 10 in use: overflow: the array is full |
| A million readings | binary search: at most 20 calls deep, because 1,000,000 can be halved only 20 times |
| Good days and bad days | linear search: best 1, average 4.0, worst 7 comparisons |

- **[The story, step by step](docs/static-array-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Access: the element at index i. O(1) in every case. |
| `update` | Update: replaces the element at index i. O(1) in every case. |
| `insert_at` | Insertion at pos (0 to n): shifts the elements from pos onwards right. Best O(1), average and worst O(n). |
| `delete_at` | Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). |
| `linear_search` | Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). |
| `binary_search` | Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). |
| `find_max` | The index of the largest element (the first, on a tie), or -1 when empty. O(n). |
| `reverse` | Reverses the elements in place, swapping from the ends inward. O(n). |
| `traverse` | Traversal: every element in order. O(n). |

The demo measures it, and prints:

```text
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```cpp
/** Access: the element at index i. O(1) in every case. */
const T &get(int i) const {
    check_index(i);
    return arr[i];
}
```

From [static_array.hpp](src/static_array.hpp).

### `update`

```cpp
/** Update: replaces the element at index i. O(1) in every case. */
void update(int i, const T &value) {
    check_index(i);
    arr[i] = value;
}
```

From [static_array.hpp](src/static_array.hpp).

### `insert_at`

```cpp
/** Insertion at pos (0 to n): shifts the elements from pos onwards right. Best O(1), average and worst O(n). */
void insert_at(int pos, const T &value) {
    if (is_full()) {
        throw std::overflow_error("overflow: the array is full");
    }
    if (pos < 0 || pos > n) {
        throw std::out_of_range("no such position");
    }
    shift_right(n - 1, pos);
    arr[pos] = value;
    n++;
}
```

From [static_array.hpp](src/static_array.hpp).

### `delete_at`

```cpp
/** Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). */
T delete_at(int pos) {
    if (n == 0) {
        throw std::underflow_error("underflow: the array is empty");
    }
    check_index(pos);
    T deleted = arr[pos];
    shift_left(pos);
    n--;
    return deleted;
}
```

From [static_array.hpp](src/static_array.hpp).

### `linear_search`

```cpp
/** Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). */
int linear_search(const T &key) const {
    return linear_search(key, 0);
}
```

From [static_array.hpp](src/static_array.hpp).

### `binary_search`

```cpp
/** Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). */
int binary_search(const T &key) const {
    return binary_search(key, 0, n - 1);
}
```

From [static_array.hpp](src/static_array.hpp).

### The functions they use

```cpp
/** Runs work that may overflow the call stack, in a child process. */
#include "child.hpp"

#include <csignal>
#include <cstdio>
#include <sys/wait.h>
#include <unistd.h>

const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
    pid_t child = fork();
    if (child == 0) {
        work();
        _exit(0);
    }
    int status;
    waitpid(child, &status, 0);
    if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        return sig == SIGSEGV || sig == SIGBUS
             ? "the call stack overflowed and the operating system stopped the process"
             : "the process was stopped by a signal";
    }
    return "finished";
}
```

```cpp
const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
    pid_t child = fork();
    if (child == 0) {
        work();
        _exit(0);
    }
    int status;
    waitpid(child, &status, 0);
    if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        return sig == SIGSEGV || sig == SIGBUS
             ? "the call stack overflowed and the operating system stopped the process"
             : "the process was stopped by a signal";
    }
    return "finished";
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. |
| [static_array.hpp](src/static_array.hpp) | A static (fixed-capacity) array of any type: n elements in arr[0] to arr[n - 1], in one block of memory. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_static_array.cpp](tests/test_static_array.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-static-array-v1](../01-static-array-v1) | with loops, for one type of element |
| [01-static-array-v2](../01-static-array-v2) | recursively, for one type of element |
| [01-static-array-v3](../01-static-array-v3) | with loops, for any type of element |
| **01-static-array-v4** | recursively, for any type of element (this project) |

---

Arrays. Next: [Dynamic Array](../../arrays/02-dynamic-array-v1) · [All projects](../../index.md)
