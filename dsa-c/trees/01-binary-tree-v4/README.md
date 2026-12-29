# Binary Tree in C

**A family tree where everyone has two places above them, and four ways to walk through it.**

![Binary Tree](docs/images/structure.svg)

A binary tree: every node has at most two nodes below it, a left one and a right one.

The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and post-order after them. Level order goes down the tree one row at a time.

Each part below a node is a smaller tree, so every walk is written recursively. The call stack remembers the way back, which takes as many frames as the tree is high.

A tree is the address of its root node, or NULL. The nodes store the addresses of their elements, which the caller keeps.

## The example

A family tree, and the ways to walk it. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everyone has two parents | Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's |
| Reading it generation by generation | level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938 |
| Following one side to the end | pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938 |
| The way back | in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made |
| Is Karl in the family? | find Karl: visits 4 people |
| One tree, any type | characters this time, for the sum (2 + 3) x 4, in post-order: 2, 3, +, 4, x |
| Good days and bad days | 1,023 people with every row full: 1023 visits, height 10 |

- **[The story, step by step](docs/binary-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `pre_order` | Pre-order: the node, then everything on its left, then everything on its right. O(n). |
| `in_order` | In-order: everything on the left, then the node, then everything on its right. O(n). |
| `post_order` | Post-order: everything on the left, everything on the right, and the node last. O(n). |
| `level_order` | Level order: row by row from the root down. O(n) for a full tree, O(n x height) at worst. |
| `size` | The number of nodes. O(n). |
| `height` | The number of rows. O(n). |
| `find` | Search. Nothing says which way to go, so O(n). |

The demo measures it, and prints:

```text
every walk visits every node once: O(n) time in the best, average and worst case
space for the way back: O(height), from about log2(n) in a full tree to n in a chain
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `pre_order`

```c
/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
Status pre_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {                         /* base case: an empty part needs no work */
        visit(root->data, context);
        pre_order(root->left, visit, context);
        pre_order(root->right, visit, context);
    }
    return STATUS_OK;
}
```

From [binary_tree.c](src/binary_tree.c).

### `in_order`

```c
/** In-order: everything on the left, then the node, then everything on its right. O(n). */
Status in_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {
        in_order(root->left, visit, context);
        visit(root->data, context);
        in_order(root->right, visit, context);
    }
    return STATUS_OK;
}
```

From [binary_tree.c](src/binary_tree.c).

### `post_order`

```c
/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
Status post_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {
        post_order(root->left, visit, context);
        post_order(root->right, visit, context);
        visit(root->data, context);
    }
    return STATUS_OK;
}
```

From [binary_tree.c](src/binary_tree.c).

### `level_order`

```c
/** Level order: row by row from the root down. O(n) for a full tree, O(n x height) at worst. */
Status level_order(const struct node *root, VisitFn visit, void *context) {
    int rows = height(root);
    for (int row = 0; row < rows; row++) {
        visit_row(root, row, visit, context);
    }
    return STATUS_OK;
}
```

From [binary_tree.c](src/binary_tree.c).

### `size`

```c
/** The number of nodes. O(n). */
int size(const struct node *root) {
    return root == NULL ? 0 : 1 + size(root->left) + size(root->right);
}
```

From [binary_tree.c](src/binary_tree.c).

### `height`

```c
/** The number of rows. O(n). */
int height(const struct node *root) {
    if (root == NULL) {
        return 0;
    }
    int left = height(root->left), right = height(root->right);
    return 1 + (left > right ? left : right);
}
```

From [binary_tree.c](src/binary_tree.c).

### The functions they use

```c
/** The binary tree's walks, written recursively. */
#include "binary_tree.h"

#include <stdlib.h>

struct node *new_node(const void *data, struct node *left, struct node *right) {
    struct node *node = malloc(sizeof *node);
    if (node != NULL) {
        node->data = data;
        node->left = left;
        node->right = right;
    }
    return node;
}
```

```c
/**
 * Frees every node. A loop in every version, since a tree too deep for recursion must still be freed: while
 * there is a left node, it is turned up to the top, until the top has only a right one.
 */
void destroy(struct node *root) {
    while (root != NULL) {
        if (root->left != NULL) {
            struct node *left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            struct node *right = root->right;
            free(root);
            root = right;
        }
    }
}
```

```c
/** Visits the nodes that are down rows below a node. */
static void visit_row(const struct node *node, int down, VisitFn visit, void *context) {
    if (node == NULL) {
        return;
    }
    if (down == 0) {
        visit(node->data, context);
        return;
    }
    visit_row(node->left, down - 1, visit, context);
    visit_row(node->right, down - 1, visit, context);
}
```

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

## The files

| File | What is in it |
| --- | --- |
| [binary_tree.c](src/binary_tree.c) | The binary tree's walks, written recursively. |
| [binary_tree.h](src/binary_tree.h) | A binary tree: every node has at most two nodes below it, a left one and a right one. |
| [child.c](src/child.c) | Runs work that may overflow the call stack, in a child process. |
| [child.h](src/child.h) | Runs work that may overflow the call stack, without losing the demo. |
| [demo.c](src/demo.c) | Follows someone who draws a family tree: a person, two parents above, and their parents above them. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binary_tree.c](tests/test_binary_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-binary-tree-v1](../01-binary-tree-v1) | with loops, for one type of element |
| [01-binary-tree-v2](../01-binary-tree-v2) | recursively, for one type of element |
| [01-binary-tree-v3](../01-binary-tree-v3) | with loops, for any type of element |
| **01-binary-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · Next: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · [All projects](../../index.md)
