# Binary Tree in C++

**A family tree where everyone has two places above them, and four ways to walk through it.**

![Binary Tree](docs/images/structure.svg)

A binary tree: every node has at most two nodes below it, a left one and a right one.

The top node is the root, and a node with nothing below it is a leaf. A list has one way to be walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between them, and post-order after them. Level order goes down the tree one row at a time.

Each part below a node is a smaller tree, so every walk is written recursively. The call stack remembers the way back, which takes as many frames as the tree is high.

## The example

A family tree, and the ways to walk it. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everyone has two parents | Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's |
| Reading it generation by generation | level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938 |
| Following one side to the end | pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938 |
| The way back | in_order(Ida) calls in_order(Ruth), which calls in_order(Nell); each call waits for the one it made |
| Is Karl in the family? | find(Karl) visits 4 people |
| One tree, any type | BinaryTree&lt;char> for the sum (2 + 3) x 4, in post-order: 2, 3, +, 4, x |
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
| `level_order` | Level order: row by row from the root down, each from left to right. O(n) for a full tree, O(n x height) at worst. |
| `size` | The number of nodes. O(n). |
| `height` | The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). |
| `find` | Search: the node that holds an element, or nullptr. Nothing says which way to go, so O(n). |

The demo measures it, and prints:

```text
every walk visits every node once: O(n) time in the best, average and worst case
space for the way back: O(height), from about log2(n) in a full tree to n in a chain
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `pre_order`

```cpp
/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
void pre_order(Visit visit, void *context) const {
    pre_order(top, visit, context);
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### `in_order`

```cpp
/** In-order: everything on the left, then the node, then everything on its right. O(n). */
void in_order(Visit visit, void *context) const {
    in_order(top, visit, context);
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### `post_order`

```cpp
/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
void post_order(Visit visit, void *context) const {
    post_order(top, visit, context);
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### `level_order`

```cpp
/** Level order: row by row from the root down, each from left to right. O(n) for a full tree, O(n x height) at worst. */
void level_order(Visit visit, void *context) const {
    int rows = height();
    for (int row = 0; row < rows; row++) {
        visit_row(top, row, visit, context);
    }
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### `size`

```cpp
/** The number of nodes. O(n). */
int size() const {
    return size(top);
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### `height`

```cpp
/** The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). */
int height() const {
    return height(top);
}
```

From [binary_tree.hpp](src/binary_tree.hpp).

### The functions they use

```cpp
/**
 * Deletes a node and all below it. A loop in every version, since a tree too deep for recursion must still be
 * deleted: while there is a left node, it is turned up to the top, until the top has only a right one.
 */
static void destroy(Node *node) {
    while (node != nullptr) {
        if (node->left != nullptr) {
            Node *left = node->left;
            node->left = left->right;
            left->right = node;
            node = left;
        } else {
            Node *right = node->right;
            delete node;
            node = right;
        }
    }
}
```

```cpp
/** Visits the nodes that are down rows below a node. */
static void visit_row(const Node *node, int down, Visit visit, void *context) {
    if (node == nullptr) {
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

```cpp
/** Runs work that may overflow the call stack, in a child process. */
#include "child.hpp"

#include <csignal>
#include <cstdio>
#include <sys/wait.h>
#include <unistd.h>

const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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

```cpp
const char *run_in_child(void (*work)(void)) {
    std::fflush(stdout);                 /* so the child does not print the parent's buffered text again */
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
| [binary_tree.hpp](src/binary_tree.hpp) | A binary tree: every node has at most two nodes below it, a left one and a right one. |
| [child.cpp](src/child.cpp) | Runs work that may overflow the call stack, in a child process. |
| [child.hpp](src/child.hpp) | Runs work that may overflow the call stack, without losing the demo. |
| [demo.cpp](src/demo.cpp) | Follows someone who draws a family tree: a person, two parents above, and their parents above them. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binary_tree.cpp](tests/test_binary_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-binary-tree-v1](../01-binary-tree-v1) | with loops, for one type of element |
| [01-binary-tree-v2](../01-binary-tree-v2) | recursively, for one type of element |
| [01-binary-tree-v3](../01-binary-tree-v3) | with loops, for any type of element |
| **01-binary-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · Next: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · [All projects](../../index.md)
