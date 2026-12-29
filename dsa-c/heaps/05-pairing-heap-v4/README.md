# Pairing Heap in C

**A help desk: a new request takes one comparison, and the tidying up waits until one is answered.**

![Pairing Heap](docs/images/structure.svg)

A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.

A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.

The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined in pairs, and then the pairs are joined to one heap, from the last to the first. That is written recursively, one call for each pair.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

A fast, simple mergeable waiting list. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A help desk on a busy day | each request has some minutes left until it must be answered, and the one with the fewest is next |
| A new request is one comparison | requests with 5 and 8 minutes, as top(those below): 5(8) |
| Two desks become one | the other desk: 4(10) |
| The first one leaves a row | 3 is answered, and 4, 7, 6, 9 and 5 are left in a row |
| Answered one after another | 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | a heap of structs: Ben 5, then Cat 10, then Ann 20 |
| Good days and bad days | call stack: one call for each pair, so 339 deep for the first of 1,000 |

- **[The story, step by step](docs/pairing-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. O(1). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(1). |
| `get_first` | The smallest element, which stays in the heap. O(1). |
| `remove_first` | Takes the smallest element out, and joins the row that is left. Average O(log n) over many, worst O(n) for one. |

The demo measures it, and prints:

```text
all 1,000 answers: best 0, average 11.0, worst 678 comparisons
first, insert and merge: O(1), always
remove_first: average O(log n) over many answers, worst O(n) for a single one
space: O(n), two pointers for each request
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```c
/** Insertion: a heap with only the new element is merged with this one. O(1). */
Status insert(PairingHeap *heap, const void *value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}
```

From [pairing_heap.c](src/pairing_heap.c).

### `merge`

```c
/** Takes every element of another heap, which is empty afterwards. O(1). */
void merge(PairingHeap *heap, PairingHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}
```

From [pairing_heap.c](src/pairing_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(1). */
Status get_first(const PairingHeap *heap, const void **value) {
    if (heap->root == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->root->value;
    return STATUS_OK;
}
```

From [pairing_heap.c](src/pairing_heap.c).

### `remove_first`

```c
/** Takes the smallest element out, and joins the row that is left. Average O(log n) over many, worst O(n) for one. */
Status remove_first(PairingHeap *heap, const void **value) {
    struct node *gone = heap->root;
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = gone->value;
    heap->root = join_all(heap, gone->below);
    free(gone);
    heap->size--;
    return STATUS_OK;
}
```

From [pairing_heap.c](src/pairing_heap.c).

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
/** Frees every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
void destroy(PairingHeap *heap) {
    struct node *top = heap->root;
    while (top != NULL) {
        struct node *next = top->below;
        if (next != NULL) {
            top->below = next->next;
            next->next = top;
        } else {
            next = top->next;
            free(top);
        }
        top = next;
    }
    heap->root = NULL;
    heap->size = 0;
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a help desk that must always know which request is the next to be answered. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [pairing_heap.c](src/pairing_heap.c) | The heap's operations, written recursively. |
| [pairing_heap.h](src/pairing_heap.h) | A pairing heap: a heap of nodes with pointers that puts work off until it has to be done. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_pairing_heap.c](tests/test_pairing_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-pairing-heap-v1](../05-pairing-heap-v1) | with loops, for one type of element |
| [05-pairing-heap-v2](../05-pairing-heap-v2) | recursively, for one type of element |
| [05-pairing-heap-v3](../05-pairing-heap-v3) | with loops, for any type of element |
| **05-pairing-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Leftist Heap](../../heaps/04-leftist-heap-v1) · Next: [Binomial Heap](../../heaps/06-binomial-heap-v1) · [All projects](../../index.md)
