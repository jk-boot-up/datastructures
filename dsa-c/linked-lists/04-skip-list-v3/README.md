# Skip List in C

**A railway line with express trains above it: ride the fastest one as far as you can, then change to a slower one.**

![Skip List](docs/images/structure.svg)

A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes.

Every node is on level 0, the ordinary sorted list. About half are also on level 1, a quarter on level 2, and so on: a coin decides. A search starts on the highest level, moves forward while the next key is smaller, then drops one level, and repeats: about log2(n) steps on average, and n in the worst case, when the coin is unlucky.

Keys and values are held through void *: the list stores addresses the caller keeps, and orders the keys with the caller's comparison function.

## The example

A train line with stopping and express services. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A train that stops everywhere | 16 stations in order of kilometre, in one sorted linked list |
| Express lines above it | level 4: Hailey Pinner |
| Ride the express, then change | find km 57: Marden after 3 steps: Hailey, Lydd, Marden |
| A station opens, and one closes | insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set |
| Any key that has an order | from a name to its kilometre, with a comparison that calls strcmp: Marden is at 57 |
| An unlucky coin | every toss is tails, so there is 1 level and no express: 13 steps to Marden again |
| Good days and bad days | find among 1,000: best 1, average 9.7, worst 24 steps |

- **[The story, step by step](docs/skip-list-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `find` | Search. Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion, on 1 to MAX_LEVEL levels. The same key twice is refused. Average O(log n), worst O(n). |
| `delete_key` | Deletion: unlinks the node from every level it is on, and frees it. Average O(log n), worst O(n). |

The demo measures it, and prints:

```text
find among 1,000: best 1, average 9.7, worst 24 steps
one sorted linked list: best 1, average 500.5, worst 1000 steps
find, insert and delete: O(log n) on average, O(n) if every toss is tails, which hardly ever happens
space: 2031 forward pointers for 1,000 stations, about 2 each: O(n)
```

## The operations in code

### `find`

```c
/** Search. Best O(1), average O(log n), worst O(n). */
Status find(const SkipList *list, const void *key, const void **value) {
    struct node *node = seek(list, list->head, list->level - 1, key);
    if (!holds(list, node, key)) {
        return STATUS_NOT_FOUND;
    }
    *value = node->value;
    return STATUS_OK;
}
```

From [skip_list.c](src/skip_list.c).

### `insert`

```c
/** Insertion, on 1 to MAX_LEVEL levels. The same key twice is refused. Average O(log n), worst O(n). */
Status insert(SkipList *list, const void *key, const void *value, int levels) {
    if (holds(list, seek(list, list->head, list->level - 1, key), key)) {
        return STATUS_DUPLICATE;
    }
    struct node *node = new_node(key, value, levels);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    if (levels > list->level) {
        list->level = levels;
    }
    link_in(list, list->head, list->level - 1, node);
    list->size++;
    return STATUS_OK;
}
```

From [skip_list.c](src/skip_list.c).

### `delete_key`

```c
/** Deletion: unlinks the node from every level it is on, and frees it. Average O(log n), worst O(n). */
Status delete_key(SkipList *list, const void *key) {
    struct node *node = unlink_key(list, list->head, list->level - 1, key);
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    free(node);
    list->size--;
    while (list->level > 1 && list->head->forward[list->level - 1] == NULL) {
        list->level--;
    }
    return STATUS_OK;
}
```

From [skip_list.c](src/skip_list.c).

### The functions they use

```c
/** A coin that tosses the same sequence for the same seed. */
#include "coin.h"

int heads(Coin *coin) {
    *coin ^= *coin << 13;                   /* scramble the bits three ways; 0 stays 0 */
    *coin ^= *coin >> 17;
    *coin ^= *coin << 5;
    return (int) (*coin & 1);
}
```

```c
/** The skip list's operations. */
#include "skip_list.h"

#include <stdlib.h>

static struct node *new_node(const void *key, const void *value, int levels) {
    struct node *node = calloc(1, sizeof *node + (size_t) levels * sizeof node->forward[0]);
    if (node != NULL) {
        node->key = key;
        node->value = value;
        node->levels = levels;
    }
    return node;
}
```

```c
/** Frees every node, along the bottom level, where they all are. */
void destroy(SkipList *list) {
    while (list->head != NULL) {
        struct node *next = list->head->forward[0];
        free(list->head);
        list->head = next;
    }
    list->size = 0;
}
```

```c
/** Links the node in on level i and every level below it that it is on. */
static void link_in(const SkipList *list, struct node *x, int i, struct node *node) {
    for (; i >= 0; i--) {
        while (is_before(list, x->forward[i], node->key)) {
            x = x->forward[i];
        }
        if (i < node->levels) {
            node->forward[i] = x->forward[i];           /* first the new node points on */
            x->forward[i] = node;                       /* then the node before it points to it */
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [coin.c](src/coin.c) | A coin that tosses the same sequence for the same seed. |
| [coin.h](src/coin.h) | A coin to toss when deciding how many levels a new node is on. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a train line whose express trains skip most stations, and what that does for a search. |
| [skip_list.c](src/skip_list.c) | The skip list's operations. |
| [skip_list.h](src/skip_list.h) | A skip list: a sorted linked list with extra levels of forward pointers that skip over many nodes. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_skip_list.c](tests/test_skip_list.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-skip-list-v1](../04-skip-list-v1) | with loops, for one type of element |
| [04-skip-list-v2](../04-skip-list-v2) | recursively, for one type of element |
| **04-skip-list-v3** | with loops, for any type of element (this project) |
| [04-skip-list-v4](../04-skip-list-v4) | recursively, for any type of element |

---

Linked lists. Before this: [Circular Linked List](../../linked-lists/03-circular-linked-list-v1) · Next: [Stack](../../stacks-and-queues/01-stack-v1) · [All projects](../../index.md)
