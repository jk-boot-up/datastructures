# Splay Tree in C

**Contacts on a phone: whoever you call moves to the top of the tree, so the people you call often are found at once.**

![Splay Tree](docs/images/structure.svg)

A splay tree: a binary search tree that brings every key it is asked for to the top.

Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up by turning the nodes on its path two at a time, which also brings everything else on that path to about half its depth. One search can still take n steps, but m searches together never take more than about m x log2(n), because a long path is cut in half by using it.

Written recursively: bring the key to the top of the part two rows down, then turn it up twice. One call handles two rows, and since the tree may be n rows high, the call stack can overflow.

The tree stores the addresses of the keys, which the caller keeps.

## The example

A phone that brings your most-called contacts to the top. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Some contacts are called more than others | you call Ann every day and the plumber once a year |
| Seven contacts | a new contact goes on top, so from Ann to Gus they make one long line |
| Calling Ann | Ann is at the bottom, so the search looks at 7 contacts |
| Calling two others | Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus)) |
| Someone who is not there | contains Bob: no, and the last contact looked at, Cat, comes to the top |
| A contact deleted | Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus)))) |
| Any key with an order | a tree of structs, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103 |
| Good days and bad days | 1,000 contacts typed in from A to Z make a line: calling the first looks at 1000 |

- **[The story, step by step](docs/splay-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | The key comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). |
| `delete_key` | Deletion: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). |
| `in_order` | Every key in order: left side, key, right side. O(n). |

The demo measures it, and prints:

```text
calling everyone once, in a mixed order: best 5, average 14.2, worst 214 contacts looked at
1,000 calls, nine in ten to the same five: best 1, average 3.8, worst 19 contacts looked at
contains, insert and delete: best O(1), average O(log n) over many calls, worst O(n) for a single one
space: O(n), two pointers for each contact and nothing to keep the tree in shape
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```c
/** The key comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). */
int contains(SplayTree *tree, const void *key) {
    tree->root = splay(tree, tree->root, key);
    return tree->root != NULL && compare(tree, key, tree->root->key) == 0;
}
```

From [splay_tree.c](src/splay_tree.c).

### `insert`

```c
/** Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). */
Status insert(SplayTree *tree, const void *key) {
    if (contains(tree, key)) {
        return STATUS_ALREADY_IN;
    }
    struct node *node = malloc(sizeof *node), *top = tree->root;
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL};
    if (top != NULL && compare(tree, key, top->key) < 0) {
        node->left = top->left;
        node->right = top;
        top->left = NULL;
    } else if (top != NULL) {
        node->left = top;
        node->right = top->right;
        top->right = NULL;
    }
    tree->root = node;
    tree->size++;
    return STATUS_OK;
}
```

From [splay_tree.c](src/splay_tree.c).

### `delete_key`

```c
/** Deletion: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). */
Status delete_key(SplayTree *tree, const void *key) {
    if (!contains(tree, key)) {
        return STATUS_NOT_FOUND;
    }
    struct node *gone = tree->root;
    tree->root = splay(tree, gone->left, key);  /* the largest of the smaller keys, with nothing on its right */
    if (tree->root == NULL) {
        tree->root = gone->right;
    } else {
        tree->root->right = gone->right;
    }
    free(gone);
    tree->size--;
    return STATUS_OK;
}
```

From [splay_tree.c](src/splay_tree.c).

### `in_order`

```c
/** Every key in order: left side, key, right side. O(n). */
void in_order(SplayTree *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}
```

From [splay_tree.c](src/splay_tree.c).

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
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(SplayTree *tree) {
    struct node *top = tree->root;
    while (top != NULL) {
        if (top->left != NULL) {
            top = turn_right(top);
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

## The files

| File | What is in it |
| --- | --- |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a phone that keeps the contacts you call most at the top. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [splay_tree.c](src/splay_tree.c) | The splay tree's operations, with a recursive splay. |
| [splay_tree.h](src/splay_tree.h) | A splay tree: a binary search tree that brings every key it is asked for to the top. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_splay_tree.c](tests/test_splay_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-splay-tree-v1](../05-splay-tree-v1) | with loops, for one type of element |
| [05-splay-tree-v2](../05-splay-tree-v2) | recursively, for one type of element |
| [05-splay-tree-v3](../05-splay-tree-v3) | with loops, for any type of element |
| **05-splay-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Red-Black Tree](../../trees/04-red-black-tree-v1) · Next: [Treap](../../trees/06-treap-v1) · [All projects](../../index.md)
