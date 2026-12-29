# Dynamic Array in C++

**A playlist that never says it is full: when the array has no room left, everything moves to one twice as long.**

![Dynamic Array](docs/images/structure.svg)

A dynamic array of any type: a static array inside, replaced by a bigger one when it is full.

When there is no room, a new array of twice the capacity is made and every element is copied across. Doubling makes those copies rare, so an append costs O(1) amortised. When only a quarter is in use the array is halved, so spare memory stays in proportion to the size.

Every walk, shift and copy is written recursively, one element per call, so it needs O(n) of call stack: a resize of a very long array overflows it.

## The example

A music playlist that grows as songs are added. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A playlist with a fixed length | a plain array of 4 songs is full after 4, and the fifth has nowhere to go |
| Songs are added | a new playlist: size 0, capacity 4 |
| The fifth song | append(Lanterns): a new array of 8, 4 songs copied, 1 written |
| Finding and moving songs | linear_search(Harbour) = 3: 4 comparisons |
| Songs are taken off | down to 2 songs in 8 places: only a quarter full, so the array halves to 4 |
| One dynamic array, any type | DynamicArray&lt;int> for lengths in seconds: [180, 215, 242] |
| How deep the calls go | copying one song per call works for a playlist; for 1,000,000 songs the call stack overflowed and the operating system stopped the process |
| Good days and bad days | append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes |

- **[The story, step by step](docs/dynamic-array-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `append` | Insertion at the end. Best O(1), worst O(n) when it has to grow; O(1) amortised. |
| `insert_at` | Insertion at pos (0 to size): shifts the elements from pos onwards right. O(n), and O(1) amortised at the end. |
| `delete_at_end` | Deletion at the end. O(1) amortised, O(n) when it has to shrink. |
| `delete_at` | Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). |
| `linear_search` | Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). |
| `traverse` | Traversal: every element in order. O(n). |
| `resize` | Moves every element into a new array of another capacity. O(n). |

The demo measures it, and prints:

```text
each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none
append, 1,025 times: best 1, average 3.0, worst 1025 copies and writes
the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised
search: best 1, average 513.0, worst 1025 comparisons
insert or delete at the beginning: every song shifts, O(n); at the end: none
space: O(n), with 1025 songs in 2048 places just after doubling: the most waste there is while growing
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

From [dynamic_array.hpp](src/dynamic_array.hpp).

### `update`

```cpp
/** Update: replaces the element at index i. O(1) in every case. */
void update(int i, const T &value) {
    check_index(i);
    arr[i] = value;
}
```

From [dynamic_array.hpp](src/dynamic_array.hpp).

### `append`

```cpp
/** Insertion at the end. Best O(1), worst O(n) when it has to grow; O(1) amortised. */
void append(const T &value) {
    insert_at(count, value);
}
```

From [dynamic_array.hpp](src/dynamic_array.hpp).

### `insert_at`

```cpp
/** Insertion at pos (0 to size): shifts the elements from pos onwards right. O(n), and O(1) amortised at the end. */
void insert_at(int pos, const T &value) {
    if (pos < 0 || pos > count) {
        throw std::out_of_range("no such position");
    }
    T copy = value;                    /* value may be an element of this array, about to move */
    if (count == max) {
        resize(2 * max);
    }
    shift_right(count - 1, pos);
    arr[pos] = copy;
    count++;
}
```

From [dynamic_array.hpp](src/dynamic_array.hpp).

### `delete_at_end`

```cpp
/** Deletion at the end. O(1) amortised, O(n) when it has to shrink. */
T delete_at_end() {
    return delete_at(count - 1);
}
```

From [dynamic_array.hpp](src/dynamic_array.hpp).

### `delete_at`

```cpp
/** Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). */
T delete_at(int pos) {
    if (is_empty()) {
        throw std::underflow_error("underflow: the array is empty");
    }
    check_index(pos);
    T deleted = arr[pos];
    shift_left(pos);
    count--;
    if (max > INITIAL_CAPACITY && count <= max / 4) {
        resize(max / 2);
    }
    return deleted;
}
```

From [dynamic_array.hpp](src/dynamic_array.hpp).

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
| [demo.cpp](src/demo.cpp) | Follows a music playlist from its first song to a long one: it grows, is searched, reordered and shortened. |
| [dynamic_array.hpp](src/dynamic_array.hpp) | A dynamic array of any type: a static array inside, replaced by a bigger one when it is full. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_dynamic_array.cpp](tests/test_dynamic_array.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-dynamic-array-v1](../02-dynamic-array-v1) | with loops, for one type of element |
| [02-dynamic-array-v2](../02-dynamic-array-v2) | recursively, for one type of element |
| [02-dynamic-array-v3](../02-dynamic-array-v3) | with loops, for any type of element |
| **02-dynamic-array-v4** | recursively, for any type of element (this project) |

---

Arrays. Before this: [Static Array](../../arrays/01-static-array-v1) · Next: [Singly Linked List](../../linked-lists/01-singly-linked-list-v1) · [All projects](../../index.md)
