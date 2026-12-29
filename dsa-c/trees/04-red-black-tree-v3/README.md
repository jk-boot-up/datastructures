# Red-Black Tree in C

**A dictionary typed in from A to Z: two colours and two rules keep the tree from becoming a long line.**

![Red-Black Tree](docs/images/structure.svg)

A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.

Two rules hold at all times. A red node never has a red node directly below it. And every way down from the root to an empty place passes the same number of black nodes. The shortest way possible is all black, and the longest has a red node after every black one, so no way is more than twice as long as another, and the tree never has more than 2 x log2(n + 1) rows.

Insertion adds a red node, which can only break the first rule. Deleting a black node breaks the second. Both are put right on the way back up, by changing colours and by turning a part. Written with loops, the path down must be remembered, so that it can be followed back up.

The tree stores the addresses of the keys, which the caller keeps.

## The example

A dictionary that must stay fast whatever order words arrive in. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A dictionary typed in from A to Z | in a plain search tree, every new word would hang to the right of the last |
| Two colours, two rules | every word is red or black |
| New words come in red | a red word does not change the number of black ones, so only the first rule can break |
| Two reds in a row: turn | cat comes below bee, and both are red, so bee comes up and turns black |
| Reds on both sides: change colours | dog comes below cat, and both are red, but ant is red as well |
| The next words | eel: (ant bee (cat* dog eel*)) |
| Words taken out | hen is red, so it just goes: ((ant bee* cat) dog (eel fox* gnu)) |
| Any key with an order | a tree of structs, ordered by the word: elm = another tree, ivy = a climber, oak = a tree |
| Good days and bad days | 1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 words looked at |

- **[The story, step by step](docs/red-black-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `separate_reds` | Puts a black node right when there are two reds in a row below it. O(1). |
| `restore_black` | One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1). True if the whole part now has a black too few. |
| `contains` | Best O(1), average and worst O(log n). |
| `insert` | Insertion: a red node where the search ends, then the path is put right. O(log n). |
| `delete_key` | Deletion: a node with two sides takes the next larger key, whose old node is freed instead. Then the path is put right if a black node was lost. O(log n). |
| `in_order` | Every key in order: left side, key, right side. O(n). |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 words looked at
1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 words looked at
the price: at most two turns for each new word and three for each one taken out, each O(1)
contains, insert and delete: O(log n) on average and at worst; best O(1), when the first word is the one sought
space: O(n), two pointers and one colour for each word
```

## The operations in code

### `separate_reds`

```c
/** Puts a black node right when there are two reds in a row below it. O(1). */
static void separate_reds(struct node **place) {
    struct node *node = *place;
    int on_left = is_red(node->left) && has_red_below(node->left);
    int on_right = is_red(node->right) && has_red_below(node->right);
    if (node->red || (!on_left && !on_right)) {
        return;
    }
    if (is_red(node->left) && is_red(node->right)) {
        node->left->red = 0;                    /* the black moves down one row, to both sides */
        node->right->red = 0;
        node->red = 1;
        return;
    }
    if (on_left && is_red(node->left->right)) {
        turn(&node->left, 1);                   /* the second red is on the inside: turn it outside first */
    } else if (on_right && is_red(node->right->left)) {
        turn(&node->right, 0);
    }
    turn(place, on_right);
    (*place)->red = 0;
    node->red = 1;
}
```

From [red_black_tree.c](src/red_black_tree.c).

### `restore_black`

```c
/**
 * One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1).
 * True if the whole part now has a black too few.
 */
static int restore_black(struct node **place, int on_left) {
    struct node *node = *place;
    struct node **other = on_left ? &node->right : &node->left;
    if ((*other)->red) {                        /* turn the red one up, so that the other side is black */
        (*other)->red = 0;
        node->red = 1;
        turn(place, on_left);
        return restore_black(on_left ? &(*place)->left : &(*place)->right, on_left);
    }
    if (!has_red_below(*other)) {               /* take a black from the other side too */
        (*other)->red = 1;
        int black_missing = !node->red;         /* a red top can turn black to make up for it */
        node->red = 0;
        return black_missing;
    }
    if (!is_red(on_left ? (*other)->right : (*other)->left)) {
        turn(other, !on_left);                  /* the red one is on the inside: turn it outside first */
    }
    turn(place, on_left);
    (*place)->red = node->red;
    (*place)->left->red = 0;
    (*place)->right->red = 0;
    return 0;
}
```

From [red_black_tree.c](src/red_black_tree.c).

### `contains`

```c
/** Best O(1), average and worst O(log n). */
int contains(const RedBlackTree *tree, const void *key) {
    const struct node *node = tree->root;
    int c;
    while (node != NULL && (c = compare(tree, key, node->key)) != 0) {
        node = c < 0 ? node->left : node->right;
    }
    return node != NULL;
}
```

From [red_black_tree.c](src/red_black_tree.c).

### `insert`

```c
/** Insertion: a red node where the search ends, then the path is put right. O(log n). */
Status insert(RedBlackTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    Status status = put(tree, place, key);
    while (status == STATUS_OK && path.length > 0) {
        separate_reds(path.places[--path.length]);
    }
    blacken_root(tree);
    return status;
}
```

From [red_black_tree.c](src/red_black_tree.c).

### `delete_key`

```c
/**
 * Deletion: a node with two sides takes the next larger key, whose old node is freed instead. Then the path is
 * put right if a black node was lost. O(log n).
 */
Status delete_key(RedBlackTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    struct node *node = *place;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (node->left != NULL && node->right != NULL) {
        add(&path, place, 0);
        place = &node->right;
        while ((*place)->left != NULL) {
            add(&path, place, 1);
            place = &(*place)->left;
        }
        node->key = (*place)->key;
    }
    int black_missing = take_out(tree, place);
    while (black_missing && path.length > 0) {
        path.length--;
        black_missing = restore_black(path.places[path.length], path.went_left[path.length]);
    }
    blacken_root(tree);
    return STATUS_OK;
}
```

From [red_black_tree.c](src/red_black_tree.c).

### `in_order`

```c
/** Every key in order: left side, key, right side. O(n). */
void in_order(const RedBlackTree *tree, VisitFn visit, void *context) {
    const struct node *waiting[MOST_ROWS], *node = tree->root;
    int n = 0;
    while (node != NULL || n > 0) {
        for (; node != NULL; node = node->left) {
            waiting[n++] = node;
        }
        node = waiting[--n];
        visit(node->key, context);
        node = node->right;
    }
}
```

From [red_black_tree.c](src/red_black_tree.c).

### The functions they use

```c
/** The red-black tree's operations, written with loops and a remembered path. */
#include "red_black_tree.h"

#include <stdlib.h>

void create(RedBlackTree *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->compare = compare;
}
```

```c
/** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
static void turn(struct node **place, int to_the_left) {
    struct node *down = *place, *up;
    if (to_the_left) {
        up = down->right;
        down->right = up->left;
        up->left = down;
    } else {
        up = down->left;
        down->left = up->right;
        up->right = down;
    }
    *place = up;
}
```

```c
/** Puts a new red node in an empty place. */
static Status put(RedBlackTree *tree, struct node **place, const void *key) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL, 1};
    *place = node;
    tree->size++;
    return STATUS_OK;
}
```

```c
/** Frees a node that has at most one side, and puts that side in its place. True if a black node was lost. */
static int take_out(RedBlackTree *tree, struct node **place) {
    struct node *gone = *place;
    struct node *rest = gone->left != NULL ? gone->left : gone->right;
    int black_missing = !gone->red && rest == NULL;
    if (rest != NULL) {
        rest->red = 0;                          /* a single node on one side is always red: it becomes the lost black */
    }
    *place = rest;
    free(gone);
    tree->size--;
    return black_missing;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [red_black_tree.c](src/red_black_tree.c) | The red-black tree's operations, written with loops and a remembered path. |
| [red_black_tree.h](src/red_black_tree.h) | A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_red_black_tree.c](tests/test_red_black_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-red-black-tree-v1](../04-red-black-tree-v1) | with loops, for one type of element |
| [04-red-black-tree-v2](../04-red-black-tree-v2) | recursively, for one type of element |
| **04-red-black-tree-v3** | with loops, for any type of element (this project) |
| [04-red-black-tree-v4](../04-red-black-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [AVL Tree](../../trees/03-avl-tree-v1) · Next: [Splay Tree](../../trees/05-splay-tree-v1) · [All projects](../../index.md)
