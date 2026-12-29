# Dynamic Array in C

**A playlist that never says it is full: when the array has no room left, everything moves to one twice as long.**

![Dynamic Array](docs/images/structure.svg)

A dynamic array (a resizable array) of any element type, whose operations are written recursively.

This is the dynamic-array-v1 project with the element type left open, the way C's standard library handles any type: element i starts at data + i x elem_size, elements are copied with memcpy, and comparisons go through a comparison function. It doubles when full and halves when a quarter full. Every loop is a recursion here: traversal, linear search, the shifts of insertion and deletion, and the copy inside a resize, one call per element, so a large resize can overflow the call stack. It combines dynamic-array-v3 with dynamic-array-v2.

## The example

A music playlist that grows as songs are added. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A playlist with a fixed length | a plain array of 4 songs is full after 4, and the fifth has nowhere to go |
| Songs are added | a new playlist: size 0, capacity 4 |
| The fifth song | appending Lanterns: a new array of 8, 4 songs copied, 1 written |
| Finding and moving songs | linear_search for Harbour: index 3, 4 comparisons |
| Songs are taken off | down to 2 songs in 8 places: only a quarter full, so the array halves to 4 |
| One dynamic array, any type | the same array for lengths in seconds: [180, 215, 242] |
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
| `resize` | A new block of new_capacity elements, copied recursively; the old block freed. O(n) time and stack. |
| `traverse` | Traversal, recursively. O(n) time and stack. |
| `linear_search` | Linear search with a comparison function, recursively. O(n) time and stack. |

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

### `resize`

```c
/** A new block of new_capacity elements, copied recursively; the old block freed. O(n) time and stack. */
static Status resize(GenericDynamicArray *a, int new_capacity) {
    unsigned char *new_data = malloc((size_t) (new_capacity > 0 ? new_capacity : 1) * a->elem_size);
    if (new_data == NULL) {
        return STATUS_NO_MEMORY;
    }
    copy_from(a, new_data, 0);
    free(a->data);
    a->data = new_data;
    a->capacity = new_capacity;
    return STATUS_OK;
}
```

From [generic_dynamic_array.c](src/generic_dynamic_array.c).

### `traverse`

```c
/** Traversal, recursively. O(n) time and stack. */
void traverse(const GenericDynamicArray *a, PrintFn print) {
    printf("[");
    traverse_from(a, print, 0);
    printf("]\n");
}
```

From [generic_dynamic_array.c](src/generic_dynamic_array.c).

### `linear_search`

```c
/** Linear search with a comparison function, recursively. O(n) time and stack. */
int linear_search(const GenericDynamicArray *a, const void *key, CompareFn compare) {
    return linear_search_from(a, key, compare, 0);
}
```

From [generic_dynamic_array.c](src/generic_dynamic_array.c).

### The functions they use

```c
/** Runs work that may overflow the call stack, in a child process. */
#define _POSIX_C_SOURCE 200809L    /* for fork and waitpid */
#include "child.h"

#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

const char *run_in_child(void (*work)(void)) {
    fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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

```c
const char *run_in_child(void (*work)(void)) {
    fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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

```c
/** Comparison and print functions: the only code that knows what the elements really are. */
#include "elements.h"

#include <stdio.h>
#include <string.h>

int compare_song(const void *a, const void *b) {
    const Song *x = a, *y = b;
    int c = strcmp(x->title, y->title);
    if (c != 0) {
        return c;
    }
    return (x->seconds > y->seconds) - (x->seconds < y->seconds);
}
```

```c
/** The generic dynamic array's operations, written recursively: one call per element. */
#include "generic_dynamic_array.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int create(GenericDynamicArray *a, size_t elem_size) {
    a->data = malloc(INITIAL_CAPACITY * elem_size);
    a->elem_size = elem_size;
    a->size = 0;
    a->capacity = INITIAL_CAPACITY;
    return a->data != NULL;
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a music playlist from its first song to a long one: it grows, is searched, reordered and shortened. |
| [elements.c](src/elements.c) | Comparison and print functions: the only code that knows what the elements really are. |
| [elements.h](src/elements.h) | The element types of the demo, and the comparison and print functions for each. |
| [generic_dynamic_array.c](src/generic_dynamic_array.c) | The generic dynamic array's operations, written recursively: one call per element. |
| [generic_dynamic_array.h](src/generic_dynamic_array.h) | A dynamic array (a resizable array) of any element type, whose operations are written recursively. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_generic_dynamic_array.c](tests/test_generic_dynamic_array.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-dynamic-array-v1](../02-dynamic-array-v1) | with loops, for one type of element |
| [02-dynamic-array-v2](../02-dynamic-array-v2) | recursively, for one type of element |
| [02-dynamic-array-v3](../02-dynamic-array-v3) | with loops, for any type of element |
| **02-dynamic-array-v4** | recursively, for any type of element (this project) |

---

Arrays. Before this: [Static Array](../../arrays/01-static-array-v1) · Next: [Singly Linked List](../../linked-lists/01-singly-linked-list-v1) · [All projects](../../index.md)
