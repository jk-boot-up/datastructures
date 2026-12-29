# Circular Linked List in C

**Friends around a table take turns: the last one points back at the first, so the game never has to start again.**

![Circular Linked List](docs/images/structure.svg)

A circular linked list of any type: the last node's next points back at the first, so there is no end.

The list is one pointer, tail, to the last node: the first is one step on, at tail->next, so both ends are within reach. No next is ever NULL, so a walk must stop when it is back where it began, not when it runs out of nodes. A function that may change tail is given its address.

The walks are written recursively. The base case is reaching tail, the last node of the lap; each waiting call keeps a frame on the call stack, so a lap of n nodes needs O(n) extra space.

Any type is held through void *: each node stores the address of an element the caller keeps.

## The example

Taking turns in a board game, round and round. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| After the last player | Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again |
| Joining the two ends | a table for one points back at itself: Ann 7 -> (back to Ann 7) |
| Joining and leaving the game | two turns into the second round: Cat 9 -> Dan 6 -> Ann 7 -> Ben 4 -> (back to Cat 9) |
| Last one standing | five players, and every third one is out: Cat 9 -> Dan 6 -> Ben 4 -> Eve 0 -> Ann 7 -> (back to Cat 9) |
| How deep the calls go | there is no NULL to stop at: the base case is the last node of the lap |
| One list, any type | the same list holding addresses of chars, for a traffic light: R -> G -> Y -> (back to R) |
| Good days and bad days | next turn, insert at either end, delete at the beginning: 1 step in every case |

- **[The story, step by step](docs/circular-linked-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `count` | Count: one lap. O(n). |
| `rotate` | Moves the turn on: one pointer changes. O(1). An empty list stays empty. |
| `insert_at_beginning` | Insertion at the beginning: between the last node and the first. O(1) in every case. |
| `insert_at_end` | Insertion at the end: the same place in the circle; then the new node becomes tail. O(1). |
| `delete_at_beginning` | Deletion at the beginning. O(1) in every case. |
| `delete_at_end` | Deletion at the end: a lap to find the node before tail. O(n). |
| `delete_by_key` | Deletes the first element equal to key. Best O(1), average and worst O(n). |
| `search` | Search: how many turns until key, or -1. Best O(1), average and worst O(n). |
| `display` | Display: one lap, and back to where it began. O(n). |

The demo measures it, and prints:

```text
search, and delete by key, among 1,000: best 1, average 500.5, worst 1000 nodes
delete at the end: a whole lap to find the node before the last, O(n), every time
space: one node and one pointer for each element, O(n); and O(n) of call stack for each lap
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `count`

```c
/** Count: one lap. O(n). */
int count(const struct node *tail) {
    if (tail == NULL) {
        return 0;
    }
    return count_from(tail->next, tail);
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

### `rotate`

```c
/** Moves the turn on: one pointer changes. O(1). An empty list stays empty. */
void rotate(struct node **tail) {
    if (*tail != NULL) {
        *tail = (*tail)->next;
    }
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

### `insert_at_beginning`

```c
/** Insertion at the beginning: between the last node and the first. O(1) in every case. */
Status insert_at_beginning(struct node **tail, const void *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    if (*tail == NULL) {
        node->next = node;              /* a list of one points at itself */
        *tail = node;
    } else {
        node->next = (*tail)->next;
        (*tail)->next = node;
    }
    return STATUS_OK;
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

### `insert_at_end`

```c
/** Insertion at the end: the same place in the circle; then the new node becomes tail. O(1). */
Status insert_at_end(struct node **tail, const void *value) {
    Status status = insert_at_beginning(tail, value);
    if (status == STATUS_OK) {
        rotate(tail);
    }
    return status;
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

### `delete_at_beginning`

```c
/** Deletion at the beginning. O(1) in every case. */
Status delete_at_beginning(struct node **tail, const void **value) {
    if (*tail == NULL) {
        return STATUS_UNDERFLOW;
    }
    delete_after(tail, *tail, value);
    return STATUS_OK;
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

### `delete_at_end`

```c
/** Deletion at the end: a lap to find the node before tail. O(n). */
Status delete_at_end(struct node **tail, const void **value) {
    if (*tail == NULL) {
        return STATUS_UNDERFLOW;
    }
    delete_after(tail, before_tail((*tail)->next, *tail), value);
    return STATUS_OK;
}
```

From [circular_linked_list.c](src/circular_linked_list.c).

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
/** The circular linked list's operations. No walk looks for NULL: a lap ends at tail. */
#include "circular_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

void destroy(struct node **tail) {
    const void *value;
    while (delete_at_beginning(tail, &value) == STATUS_OK) {
    }
}
```

```c
/** Unlinks and frees the node after this one. The only node is the node after itself. */
static void delete_after(struct node **tail, struct node *before, const void **value) {
    struct node *old = before->next;
    *value = old->data;
    if (old == before) {
        *tail = NULL;
    } else {
        before->next = old->next;
        if (old == *tail) {
            *tail = before;
        }
    }
    free(old);
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [circular_linked_list.c](src/circular_linked_list.c) | The circular linked list's operations. |
| [circular_linked_list.h](src/circular_linked_list.h) | A circular linked list of any type: the last node's next points back at the first, so there is no end. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a board game from the first turn to the last player left, round and round the table. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_circular_linked_list.c](tests/test_circular_linked_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-linked-list-v1](../03-circular-linked-list-v1) | with loops, for one type of element |
| [03-circular-linked-list-v2](../03-circular-linked-list-v2) | recursively, for one type of element |
| [03-circular-linked-list-v3](../03-circular-linked-list-v3) | with loops, for any type of element |
| **03-circular-linked-list-v4** | recursively, for any type of element (this project) |

---

Linked lists. Before this: [Doubly Linked List](../../linked-lists/02-doubly-linked-list-v1) · Next: [Skip List](../../linked-lists/04-skip-list-v1) · [All projects](../../index.md)
