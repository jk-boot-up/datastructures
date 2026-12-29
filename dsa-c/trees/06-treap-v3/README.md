# Treap in C

**Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height.**

![Treap](docs/images/structure.svg)

A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.

Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only one possible shape, the one a plain search tree would have if the keys had arrived in the order of their numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever order the keys really arrived in.

Insertion splits a part in two, the smaller and the larger keys, and deletion merges two parts. Both are written with a loop that goes down once.

The treap stores the addresses of the keys, which the caller keeps, and orders them with the caller's comparison function.

## The example

A queue of tickets where a coin toss keeps the line balanced. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Tickets come in order | a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly |
| A number out of a hat | so every ticket also draws a number, and a higher number goes above a lower one |
| A new ticket | ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left |
| A lucky draw | ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left |
| A ticket is finished | ticket 5 leaves two parts, the smaller tickets and the larger ones |
| The order they came in does not matter | the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -)) |
| Any key with an order | a treap of structs, ordered by number: 10 Ben, 11 Cat, 12 Ann |
| Good days and bad days | 1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at |

- **[The story, step by step](docs/treap-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Best O(1), average O(log n), worst O(n), which takes very unlucky draws. |
| `insert` | Insertion, with a number drawn at random. Average O(log n), worst O(n). |
| `delete_key` | Deletion: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). |
| `in_order` | Every key in order: left side, key, right side. While a node has a left side, that side's largest node is made to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n). |

The demo measures it, and prints:

```text
1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at
1,000 tickets that arrived in order: best 1, average 11.3, worst 20 tickets looked at
1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1000 tickets looked at
contains, insert and delete: best O(1) for the ticket at the top, average O(log n), worst O(n)
space: O(n), two pointers and one drawn number for each ticket
```

## The operations in code

### `contains`

```c
/** Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
int contains(const Treap *tree, const void *key) {
    struct node *root = tree->root;
    return *find(tree, &root, key) != NULL;
}
```

From [treap.c](src/treap.c).

### `insert`

```c
/** Insertion, with a number drawn at random. Average O(log n), worst O(n). */
Status insert(Treap *tree, const void *key) {
    tree->random ^= tree->random << 13;         /* xorshift: a small generator of random-looking numbers */
    tree->random ^= tree->random >> 17;
    tree->random ^= tree->random << 5;
    return insert_with_draw(tree, key, (int) (tree->random & 0x7fffffff));
}
```

From [treap.c](src/treap.c).

### `delete_key`

```c
/** Deletion: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). */
Status delete_key(Treap *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    struct node *gone = *place;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *place = merge(gone->left, gone->right);
    free(gone);
    tree->size--;
    return STATUS_OK;
}
```

From [treap.c](src/treap.c).

### `in_order`

```c
/**
 * Every key in order: left side, key, right side. While a node has a left side, that side's largest node is made
 * to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n).
 */
void in_order(Treap *tree, VisitFn visit, void *context) {
    struct node *node = tree->root;
    while (node != NULL) {
        if (node->left != NULL) {
            struct node *back = node->left;
            while (back->right != NULL && back->right != node) {
                back = back->right;
            }
            if (back->right == NULL) {
                back->right = node;
                node = node->left;
                continue;
            }
            back->right = NULL;
        }
        visit(node->key, context);
        node = node->right;
    }
}
```

From [treap.c](src/treap.c).

### The functions they use

```c
/** The treap's operations, with split and merge written as loops. */
#include "treap.h"

#include <stdlib.h>

void create(Treap *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->random = 2026;
    tree->compare = compare;
}
```

```c
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(Treap *tree) {
    struct node *top = tree->root;
    while (top != NULL) {
        if (top->left != NULL) {
            struct node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            struct node *right = top->right;
            free(top);
            top = right;
        }
    }
    tree->root = NULL;
    tree->size = 0;
}
```

```c
/** Splits a part into the keys that are smaller than the given one, and those that are larger. */
static void split(const Treap *tree, struct node *part, const void *key, struct node **smaller, struct node **larger) {
    while (part != NULL) {
        if (compare(tree, part->key, key) < 0) {        /* the node and its left side are smaller; only its right is split */
            *smaller = part;
            smaller = &part->right;
            part = part->right;
        } else {
            *larger = part;
            larger = &part->left;
            part = part->left;
        }
    }
    *smaller = *larger = NULL;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [treap.c](src/treap.c) | The treap's operations, with split and merge written as loops. |
| [treap.h](src/treap.h) | A treap: a search tree from left to right, and a heap from top to bottom. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_treap.c](tests/test_treap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-treap-v1](../06-treap-v1) | with loops, for one type of element |
| [06-treap-v2](../06-treap-v2) | recursively, for one type of element |
| **06-treap-v3** | with loops, for any type of element (this project) |
| [06-treap-v4](../06-treap-v4) | recursively, for any type of element |

---

Trees. Before this: [Splay Tree](../../trees/05-splay-tree-v1) · Next: [B-Tree](../../trees/07-b-tree-v1) · [All projects](../../index.md)
