# Doubly Linked List in C

**A photo viewer that goes forwards and backwards, because every photo knows both of its neighbours.**

![Doubly Linked List](docs/images/structure.svg)

A doubly linked list of any type: each node points at the node after it and the node before it.

The list keeps head, the first node, and tail, the last. The second pointer in each node costs memory and one more change per operation, and buys two things: the list can be walked backwards, and the last node can be deleted in one step.

The walks are written recursively: deal with one node, then call the same function for the rest. Each waiting call keeps a frame on the call stack, so a walk over n nodes needs O(n) extra space.

Any type is held through void *: each node stores the address of an element the caller keeps.

## The example

A photo viewer with Previous and Next. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A viewer that can only go forwards | beach, harbour, blurry, sunset: next is one step |
| A pointer each way | NULL <- beach (4MB) <-> harbour (5MB) <-> blurry (3MB) <-> sunset (6MB) -> NULL |
| The bad photo goes | harbour and sunset now point at each other: NULL <- beach (4MB) <-> harbour (5MB) <-> sunset (6MB) -> NULL |
| Photos added anywhere | airport first, lunch at position 2: NULL <- airport (2MB) <-> beach (4MB) <-> lunch (1MB) <-> harbour (5MB) -> NULL |
| The last photo | one photo is both head and tail: NULL <- airport (2MB) -> NULL |
| How deep the calls go | a walk keeps one call waiting for each node; inserting and deleting at the ends keeps none |
| One list, any type | the same list holding addresses of ints: NULL <- 4 <-> 5 <-> 6 -> NULL |
| Good days and bad days | insert or delete at either end: 1 step in the best, average and worst case |

- **[The story, step by step](docs/doubly-linked-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert_between` | Links a new node between two neighbours; NULL on a side means that end of the list. O(1). |
| `unlink_node` | Makes a node's neighbours point past it, then frees it. O(1): both neighbours are known. |
| `count` | Count: visits every node once. O(n). |
| `insert_at_beginning` | Insertion at the beginning. O(1) in every case. |
| `insert_at_end` | Insertion at the end: tail is already known, so there is no walk. O(1) in every case. |
| `insert_at_position` | Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). |
| `delete_at_beginning` | Deletion at the beginning. O(1) in every case. |
| `delete_at_end` | Deletion at the end: tail->prev is the new tail, with no walk. O(1) in every case. |
| `delete_by_key` | Deletes the first element equal to key. Best O(1), average and worst O(n). |
| `search` | Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). |
| `reverse` | Reverse: each node's two pointers change places, and so do head and tail. O(n). |
| `display` | Display from head to tail. O(n). |
| `display_backward` | Display from tail to head, along the prev pointers. O(n). |

The demo measures it, and prints:

```text
insert or delete at either end: 1 step in the best, average and worst case
search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert_between`

```c
/** Links a new node between two neighbours; NULL on a side means that end of the list. O(1). */
static Status insert_between(DoublyLinkedList *list, struct node *before, struct node *after, const void *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->prev = before;
    node->next = after;
    if (before == NULL) {
        list->head = node;
    } else {
        before->next = node;
    }
    if (after == NULL) {
        list->tail = node;
    } else {
        after->prev = node;
    }
    return STATUS_OK;
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

### `unlink_node`

```c
/** Makes a node's neighbours point past it, then frees it. O(1): both neighbours are known. */
static Status unlink_node(DoublyLinkedList *list, struct node *node, const void **value) {
    if (node == NULL) {
        return STATUS_UNDERFLOW;
    }
    if (node->prev == NULL) {
        list->head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next == NULL) {
        list->tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    *value = node->data;
    free(node);
    return STATUS_OK;
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

### `count`

```c
/** Count: visits every node once. O(n). */
int count(const DoublyLinkedList *list) {
    return count_from(list->head);
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

### `insert_at_beginning`

```c
/** Insertion at the beginning. O(1) in every case. */
Status insert_at_beginning(DoublyLinkedList *list, const void *value) {
    return insert_between(list, NULL, list->head, value);
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

### `insert_at_end`

```c
/** Insertion at the end: tail is already known, so there is no walk. O(1) in every case. */
Status insert_at_end(DoublyLinkedList *list, const void *value) {
    return insert_between(list, list->tail, NULL, value);
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

### `insert_at_position`

```c
/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
Status insert_at_position(DoublyLinkedList *list, int pos, const void *value) {
    if (pos < 0) {
        return STATUS_OUT_OF_RANGE;
    }
    return insert_from(list, NULL, list->head, pos, value);
}
```

From [doubly_linked_list.c](src/doubly_linked_list.c).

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
/** The doubly linked list's operations: every insertion and deletion goes through two small helpers. */
#include "doubly_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

void create(DoublyLinkedList *list) {
    list->head = list->tail = NULL;
}
```

```c
/** Moves the gap between before and after along by one node at a time, until pos is 0. */
static Status insert_from(DoublyLinkedList *list, struct node *before, struct node *after, int pos, const void *value) {
    if (pos == 0) {
        return insert_between(list, before, after, value);
    }
    if (after == NULL) {
        return STATUS_OUT_OF_RANGE;
    }
    return insert_from(list, after, after->next, pos - 1, value);
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows someone looking through holiday photos: next, previous, and deleting the bad ones. |
| [doubly_linked_list.c](src/doubly_linked_list.c) | The doubly linked list's operations: every insertion and deletion goes through two small helpers. |
| [doubly_linked_list.h](src/doubly_linked_list.h) | A doubly linked list of any type: each node points at the node after it and the node before it. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_doubly_linked_list.c](tests/test_doubly_linked_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-doubly-linked-list-v1](../02-doubly-linked-list-v1) | with loops, for one type of element |
| [02-doubly-linked-list-v2](../02-doubly-linked-list-v2) | recursively, for one type of element |
| [02-doubly-linked-list-v3](../02-doubly-linked-list-v3) | with loops, for any type of element |
| **02-doubly-linked-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Singly Linked List](../../linked-lists/01-singly-linked-list-v1) · Next: [Circular Linked List](../../linked-lists/03-circular-linked-list-v1) · [All projects](../../index.md)
