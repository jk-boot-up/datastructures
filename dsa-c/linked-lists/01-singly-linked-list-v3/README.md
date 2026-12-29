# Singly Linked List in C

**A treasure hunt in which every clue only knows the next one, so a new clue needs two changes and nothing else moves.**

![Singly Linked List](docs/images/structure.svg)

A singly linked list of any type: each node holds one element and a pointer to the next node.

The list is one pointer, head, to the first node; the last node's next is NULL. Inserting or deleting at a known place changes one or two pointers and shifts nothing, but reaching a place means walking there from head. A function that may change head is given its address, struct node **head.

Any type is held through void *: each node stores the address of an element the caller keeps.

## The example

A treasure hunt: each clue says where the next one is. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A route that keeps changing | the clues are at the oak, the bridge and the barn, in that order |
| Each clue points at the next | oak (40m) -> bridge (120m) -> barn (75m) -> NULL |
| A new place to start | the gate goes first, 2 pointers set and nothing shifted: gate (10m) -> oak (40m) -> bridge (120m) -> barn (75m) -> NULL |
| Where is the barn? | search for the barn: position 4, 5 nodes looked at, one after another |
| Clues taken away | the bridge is closed; the well now points past it: gate (10m) -> oak (40m) -> well (60m) -> barn (75m) -> NULL |
| The hunt in reverse | every pointer turned round: barn (75m) -> well (60m) -> oak (40m) -> NULL |
| One list, any type | the same list holding addresses of ints: 10 -> 60 -> 75 -> NULL |
| Good days and bad days | insert or delete at the beginning: 1 step in the best, average and worst case |

- **[The story, step by step](docs/singly-linked-list-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `count` | Count: visits every node once. O(n) time. |
| `insert_at_beginning` | Insertion at the beginning: the new node points at the old head. O(1) in every case. |
| `insert_at_end` | Insertion at the end: walk to the last node, then link one more. O(n). |
| `insert_at_position` | Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). |
| `delete_at_beginning` | Deletion at the beginning: head moves on to the second node. O(1) in every case. |
| `delete_at_end` | Deletion at the end: walk to the last node. O(n): nothing points backwards. |
| `delete_by_key` | Deletes the first element equal to key. Best O(1), average and worst O(n). |
| `search` | Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). |
| `reverse` | Reverse: every next pointer is turned round to point at the node before. O(n). |
| `display` | Display: every element in order. O(n). |

The demo measures it, and prints:

```text
insert or delete at the beginning: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 nodes
insert or delete at the end: the whole walk, O(n), every time
space: one node and one pointer for each element, O(n); a walk needs O(1) more
```

## The operations in code

### `count`

```c
/** Count: visits every node once. O(n) time. */
int count(const struct node *head) {
    int n = 0;
    for (; head != NULL; head = head->next) {
        n++;
    }
    return n;
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### `insert_at_beginning`

```c
/** Insertion at the beginning: the new node points at the old head. O(1) in every case. */
Status insert_at_beginning(struct node **head, const void *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->next = *head;
    *head = node;
    return STATUS_OK;
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### `insert_at_end`

```c
/** Insertion at the end: walk to the last node, then link one more. O(n). */
Status insert_at_end(struct node **head, const void *value) {
    while (*head != NULL) {
        head = &(*head)->next;          /* head is now the address of some node's next pointer */
    }
    return insert_at_beginning(head, value);
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### `insert_at_position`

```c
/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
Status insert_at_position(struct node **head, int pos, const void *value) {
    if (pos < 0) {
        return STATUS_OUT_OF_RANGE;
    }
    for (int i = 0; i < pos; i++) {
        if (*head == NULL) {
            return STATUS_OUT_OF_RANGE;
        }
        head = &(*head)->next;
    }
    return insert_at_beginning(head, value);
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### `delete_at_beginning`

```c
/** Deletion at the beginning: head moves on to the second node. O(1) in every case. */
Status delete_at_beginning(struct node **head, const void **value) {
    if (*head == NULL) {
        return STATUS_UNDERFLOW;
    }
    struct node *old = *head;
    *value = old->data;
    *head = old->next;
    free(old);
    return STATUS_OK;
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### `delete_at_end`

```c
/** Deletion at the end: walk to the last node. O(n): nothing points backwards. */
Status delete_at_end(struct node **head, const void **value) {
    while (*head != NULL && (*head)->next != NULL) {
        head = &(*head)->next;
    }
    return delete_at_beginning(head, value);
}
```

From [singly_linked_list.c](src/singly_linked_list.c).

### The functions they use

```c
/** The singly linked list's operations. */
#include "singly_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

/** Frees every node. A loop in every version: a list too long for recursion must still be freed. */
void destroy(struct node **head) {
    while (*head != NULL) {
        struct node *old = *head;
        *head = old->next;
        free(old);
    }
}
```

```c
/** Frees every node. A loop in every version: a list too long for recursion must still be freed. */
void destroy(struct node **head) {
    while (*head != NULL) {
        struct node *old = *head;
        *head = old->next;
        free(old);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a treasure hunt: each clue says where the next one is, and the organiser changes the route. |
| [singly_linked_list.c](src/singly_linked_list.c) | The singly linked list's operations. |
| [singly_linked_list.h](src/singly_linked_list.h) | A singly linked list of any type: each node holds one element and a pointer to the next node. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_singly_linked_list.c](tests/test_singly_linked_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-singly-linked-list-v1](../01-singly-linked-list-v1) | with loops, for one type of element |
| [01-singly-linked-list-v2](../01-singly-linked-list-v2) | recursively, for one type of element |
| **01-singly-linked-list-v3** | with loops, for any type of element (this project) |
| [01-singly-linked-list-v4](../01-singly-linked-list-v4) | recursively, for any type of element |

---

Linked lists. Before this: [Dynamic Array](../../arrays/02-dynamic-array-v1) · Next: [Doubly Linked List](../../linked-lists/02-doubly-linked-list-v1) · [All projects](../../index.md)
