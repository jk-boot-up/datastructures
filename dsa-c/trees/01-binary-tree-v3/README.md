# Binary Tree in C

**A family tree where everyone has two places above them, and four ways to walk through it.**

![Binary Tree](docs/images/structure.svg)

A binary tree: every node has at most two nodes below it, a left one and a right one.

The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and post-order after them. Level order goes down the tree one row at a time.

The walks are written with loops, so they must remember the way back themselves: the nodes they have passed wait on a stack. It never holds more nodes than the tree is high.

A tree is the address of its root node, or NULL. The nodes store the addresses of their elements, which the caller keeps.

## The example

A family tree, and the ways to walk it. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everyone has two parents | Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's |
| Reading it generation by generation | level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938 |
| Following one side to the end | pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938 |
| The way back | after Nell the walk must return to Ruth, but Nell has no pointer to Ruth |
| Is Karl in the family? | find Karl: visits 4 people |
| One tree, any type | characters this time, for the sum (2 + 3) x 4, in post-order: 2, 3, +, 4, x |
| Good days and bad days | 1,023 people with every row full: 1023 visits, height 10 |

- **[The story, step by step](docs/binary-tree-v3-explained.md)**, with a picture for each step and what the demo prints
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
| `level_order` | Level order: row by row from the root down, each row from left to right. O(n). |
| `size` | The number of nodes. O(n). |
| `height` | The number of rows. O(n). |
| `find` | Search. Nothing says which way to go, so O(n). |

The demo measures it, and prints:

```text
every walk visits every node once: O(n) time in the best, average and worst case
space for the way back: O(height), from about log2(n) in a full tree to n in a chain
```

## The operations in code

### `pre_order`

```c
/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
Status pre_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    if (root != NULL) {
        push(&waiting, root);
    }
    while (waiting.count > 0) {
        const struct node *node = pop(&waiting);
        visit(node->data, context);
        if (node->right != NULL) {
            push(&waiting, node->right);        /* pushed first, so that it comes out after the left */
        }
        if (node->left != NULL) {
            push(&waiting, node->left);
        }
    }
    return finish(&waiting);
}
```

From [binary_tree.c](src/binary_tree.c).

### `in_order`

```c
/** In-order: everything on the left, then the node, then everything on its right. O(n). */
Status in_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    const struct node *node = root;
    while (node != NULL || waiting.count > 0) {
        for (; node != NULL; node = node->left) {
            push(&waiting, node);               /* as far left as possible, remembering the way */
        }
        if (waiting.capacity < 0) {
            break;
        }
        node = pop(&waiting);
        visit(node->data, context);
        node = node->right;
    }
    return finish(&waiting);
}
```

From [binary_tree.c](src/binary_tree.c).

### `post_order`

```c
/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
Status post_order(const struct node *root, VisitFn visit, void *context) {
    Nodes waiting = {0};
    const struct node *node = root, *last_visited = NULL;
    while (node != NULL || waiting.count > 0) {
        for (; node != NULL; node = node->left) {
            push(&waiting, node);
        }
        if (waiting.capacity < 0) {
            break;
        }
        const struct node *above = waiting.nodes[waiting.count - 1];
        if (above->right != NULL && above->right != last_visited) {
            node = above->right;                /* its right side has not been done yet */
        } else {
            visit(above->data, context);
            last_visited = pop(&waiting);
        }
    }
    return finish(&waiting);
}
```

From [binary_tree.c](src/binary_tree.c).

### `level_order`

```c
/** Level order: row by row from the root down, each row from left to right. O(n). */
Status level_order(const struct node *root, VisitFn visit, void *context) {
    Nodes row = {0};
    if (root != NULL) {
        push(&row, root);
    }
    for (; row.count > 0; go_down(&row)) {
        for (int i = 0; i < row.count; i++) {
            visit(row.nodes[i]->data, context);
        }
    }
    return finish(&row);
}
```

From [binary_tree.c](src/binary_tree.c).

### `size`

```c
/** The number of nodes. O(n). */
int size(const struct node *root) {
    int nodes, rows;
    measure(root, &nodes, &rows);
    return nodes;
}
```

From [binary_tree.c](src/binary_tree.c).

### `height`

```c
/** The number of rows. O(n). */
int height(const struct node *root) {
    int nodes, rows;
    measure(root, &nodes, &rows);
    return rows;
}
```

From [binary_tree.c](src/binary_tree.c).

### The functions they use

```c
/** The binary tree's walks, written with loops and a stack of waiting nodes. */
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
/** Adds a node at the end. When there is no memory, or there was none before, capacity becomes -1. */
static void push(Nodes *list, const struct node *node) {
    if (list->count == list->capacity) {
        int capacity = list->capacity == 0 ? 16 : 2 * list->capacity;
        const struct node **bigger = realloc(list->nodes, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            free(list->nodes);
            *list = (Nodes) {NULL, 0, -1};
            return;
        }
        list->nodes = bigger;
        list->capacity = capacity;
    }
    if (list->capacity > 0) {
        list->nodes[list->count++] = node;
    }
}
```

```c
/** Replaces a row by the one below it: the left and right nodes of every node in it. */
static void go_down(Nodes *row) {
    Nodes next = {0};
    for (int i = 0; i < row->count && next.capacity >= 0; i++) {
        if (row->nodes[i]->left != NULL) {
            push(&next, row->nodes[i]->left);
        }
        if (row->nodes[i]->right != NULL) {
            push(&next, row->nodes[i]->right);
        }
    }
    free(row->nodes);
    *row = next;
}
```

## The files

| File | What is in it |
| --- | --- |
| [binary_tree.c](src/binary_tree.c) | The binary tree's walks, written with loops and a stack of waiting nodes. |
| [binary_tree.h](src/binary_tree.h) | A binary tree: every node has at most two nodes below it, a left one and a right one. |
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
| **01-binary-tree-v3** | with loops, for any type of element (this project) |
| [01-binary-tree-v4](../01-binary-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · Next: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · [All projects](../../index.md)
