# Binary Search Tree in C

**The game of higher or lower as a tree: each question throws away half of the numbers.**

![Binary Search Tree](docs/images/structure.svg)

A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.

Comparing a key with one node says which side it must be on, so a search goes down one path and never looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys arrive in a mixed order, but n when they arrive sorted, because then every key goes to the same side.

The tree stores the addresses of the keys, which the caller keeps, and orders them with the caller's comparison function.

## The example

A guessing game: higher or lower?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Higher or lower? | a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes |
| Questions in a tree | 50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right |
| Playing the game | contains 37: yes, lower than 50, higher than 25, found: 3 questions |
| All in order | left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87 |
| Numbers taken out | 12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87)) |
| Any key with an order | a tree of structs, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben |
| Good days and bad days | 1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 questions |

- **[The story, step by step](docs/binary-search-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). |
| `delete_key` | Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next larger key, the smallest on its right, and that key's old node is freed instead. Average O(log n), worst O(n). |
| `min_key` | The smallest key: as far left as possible. O(height). |
| `max_key` | The largest key: as far right as possible. O(height). |
| `in_order` | Every key in order: left side, key, right side. While a node has a left side, that side's largest node is made to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 questions
1,000 numbers that arrived sorted: best 1, average 500.5, worst 1000 questions
contains, insert and delete: O(height), which is O(log n) on average and O(n) at worst
space: O(n), two pointers for each key
```

## The operations in code

### `contains`

```c
/** Best O(1), average O(log n), worst O(n). */
int contains(const BinarySearchTree *tree, const void *key) {
    struct node *root = tree->root;
    return *find(tree, &root, key) != NULL;
}
```

From [binary_search_tree.c](src/binary_search_tree.c).

### `insert`

```c
/** Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). */
Status insert(BinarySearchTree *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL};
    *place = node;
    tree->size++;
    return STATUS_OK;
}
```

From [binary_search_tree.c](src/binary_search_tree.c).

### `delete_key`

```c
/**
 * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next
 * larger key, the smallest on its right, and that key's old node is freed instead. Average O(log n), worst O(n).
 */
Status delete_key(BinarySearchTree *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    struct node *gone = *place;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (gone->left != NULL && gone->right != NULL) {
        place = smallest(&gone->right);
        gone->key = (*place)->key;
        gone = *place;
    }
    *place = gone->left != NULL ? gone->left : gone->right;
    free(gone);
    tree->size--;
    return STATUS_OK;
}
```

From [binary_search_tree.c](src/binary_search_tree.c).

### `min_key`

```c
/** The smallest key: as far left as possible. O(height). */
Status min_key(const BinarySearchTree *tree, const void **key) {
    const struct node *node = tree->root;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    while (node->left != NULL) {
        node = node->left;
    }
    *key = node->key;
    return STATUS_OK;
}
```

From [binary_search_tree.c](src/binary_search_tree.c).

### `max_key`

```c
/** The largest key: as far right as possible. O(height). */
Status max_key(const BinarySearchTree *tree, const void **key) {
    const struct node *node = tree->root;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    while (node->right != NULL) {
        node = node->right;
    }
    *key = node->key;
    return STATUS_OK;
}
```

From [binary_search_tree.c](src/binary_search_tree.c).

### `in_order`

```c
/**
 * Every key in order: left side, key, right side. While a node has a left side, that side's largest node is made
 * to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n).
 */
void in_order(const BinarySearchTree *tree, VisitFn visit, void *context) {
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

From [binary_search_tree.c](src/binary_search_tree.c).

### The functions they use

```c
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(BinarySearchTree *tree) {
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

## The files

| File | What is in it |
| --- | --- |
| [binary_search_tree.c](src/binary_search_tree.c) | The search tree's operations. |
| [binary_search_tree.h](src/binary_search_tree.h) | A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a guessing game, higher or lower, and the tree that its questions make. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binary_search_tree.c](tests/test_binary_search_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-binary-search-tree-v1](../02-binary-search-tree-v1) | with loops, for one type of element |
| [02-binary-search-tree-v2](../02-binary-search-tree-v2) | recursively, for one type of element |
| **02-binary-search-tree-v3** | with loops, for any type of element (this project) |
| [02-binary-search-tree-v4](../02-binary-search-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Binary Tree](../../trees/01-binary-tree-v1) · Next: [AVL Tree](../../trees/03-avl-tree-v1) · [All projects](../../index.md)
