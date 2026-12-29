# Persistent List in C

**A list that never changes: each edit gives a new one, and nearly everything is shared.**

![Persistent List](docs/images/structure.svg)

A list that never changes. Each change gives a new list, and the old one stays as it was.

The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first of them has to lead to something new, and so has the one before it, up to the front. A node counts who leads to it, and is freed when nobody does any more.

The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.

Any type is held through void *: each node stores the address of a value that the caller keeps.

## The example

Every earlier version of a document, kept for free. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Going back to yesterday | a letter is changed again and again, and we want to be able to go back to every earlier state |
| A list that never changes | so never change a list, but make a new one that uses as much as it can of the old one |
| One more line at the front | second: Monday / Dear Ben, / how are you? / Yours, Ann |
| Changing a line | third:  Monday / Dear Ben, / come to tea! / Yours, Ann |
| Taking a line out, and putting one in | fourth: Dear Ben, / come to tea! / Yours, Ann |
| Everything is still there | first:  Dear Ben, / how are you? / Yours, Ann |
| Any type of value | a list of structs: Hello! by Ben, then Hello you! by Cat |
| How deep the calls go | changing the last of 1,000,000 lines: the call stack overflowed and the operating system stopped the process, one waiting call for each node |
| Good days and bad days | 1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made |

- **[The story, step by step](docs/persistent-list-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `with_first` | Always O(1): one new node, and all others are shared. |
| `without_first` | Always O(1), and nothing is made. |
| `with_value` | Best O(1), average and worst O(n). |
| `with_inserted` | All from the place on come behind the new value. Best O(1), average and worst O(n). |
| `without` | Best O(1), average and worst O(n). |

The demo measures it, and prints:

```text
1,000 lines, and each is changed once: best 1, average 500.5, worst 1000 nodes made
with_first and without_first: always O(1)
get, with_value, with_inserted and without: best O(1) at the front, average and worst O(n)
space: O(n) for the first list, and for each change only the nodes that it makes
and O(n) of call stack while a node at the end is changed
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `with_first`

```c
/** Always O(1): one new node, and all others are shared. */
Status with_first(const PersistentList *old, const void *value, PersistentList *list) {
    list->head = new_node(value, use(old->head));
    list->size = list->head == NULL ? 0 : old->size + 1;
    return list->head == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}
```

From [persistent_list.c](src/persistent_list.c).

### `without_first`

```c
/** Always O(1), and nothing is made. */
Status without_first(const PersistentList *old, PersistentList *list) {
    create(list);
    if (old->size == 0) {
        return STATUS_NO_SUCH_PLACE;
    }
    list->head = use(old->head->next);
    list->size = old->size - 1;
    return STATUS_OK;
}
```

From [persistent_list.c](src/persistent_list.c).

### `with_value`

```c
/** Best O(1), average and worst O(n). */
Status with_value(const PersistentList *old, int place, const void *value, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = changed(old->head, place, value, &status);
    return finish(list, head, old->size, status);
}
```

From [persistent_list.c](src/persistent_list.c).

### `with_inserted`

```c
/** All from the place on come behind the new value. Best O(1), average and worst O(n). */
Status with_inserted(const PersistentList *old, int place, const void *value, PersistentList *list) {
    create(list);
    if (place < 0 || place > old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = inserted(old->head, place, value, &status);
    return finish(list, head, old->size + 1, status);
}
```

From [persistent_list.c](src/persistent_list.c).

### `without`

```c
/** Best O(1), average and worst O(n). */
Status without(const PersistentList *old, int place, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = taken_out(old->head, place, &status);
    return finish(list, head, old->size - 1, status);
}
```

From [persistent_list.c](src/persistent_list.c).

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
/** One less leads to this node. When it was the last one, the node goes, and one less leads to the next node. */
static void let_go(struct node *node) {
    while (node != NULL && --node->users == 0) {
        struct node *next = node->next;
        free(node);
        node = next;
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [persistent_list.c](src/persistent_list.c) | Making new lists out of old ones, recursively. |
| [persistent_list.h](src/persistent_list.h) | A list that never changes. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_persistent_list.c](tests/test_persistent_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-persistent-list-v1](../04-persistent-list-v1) | with loops, for one type of element |
| [04-persistent-list-v2](../04-persistent-list-v2) | recursively, for one type of element |
| [04-persistent-list-v3](../04-persistent-list-v3) | with loops, for any type of element |
| **04-persistent-list-v4** | recursively, for any type of element (this project) |

---

Specialised. Before this: [Sparse Table](../../specialised/03-sparse-table-v1) · [All projects](../../index.md)
