# AVL Tree in C

**A search tree that turns a little whenever one side gets too deep, so it never becomes a long line.**

![AVL Tree](docs/images/structure.svg)

An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors, Adelson-Velsky and Landis.

At every node the left and right sides may differ in height by one row at most. An insertion or a deletion can break that rule only on the path it took, so on the way back up each node on the path is checked, and turned if one side has become two rows higher. The tree therefore never has more than about 1.44 x log2(n) rows, whatever order the keys arrive in.

Written with loops, the path must be remembered, so that it can be followed back up.

The tree stores the addresses of the keys, which the caller keeps, and orders them with the caller's comparison function.

## The example

The same guessing game, kept fair as names are added. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| An unfair game | in the game of higher or lower, a good first question splits the numbers in two halves |
| A rule that keeps it fair | at every number, the left and right sides may differ by one row at most |
| One turn | 3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right |
| The other numbers arrive | 4 arrives: (1 2 (- 3 4)) |
| Two turns | 10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside |
| Numbers taken out | without 1 and 3: (2 4 (5 6 7)) |
| Any key with an order | a tree of structs, ordered by name: Ann (31), Ben (9), Cat (54) |
| Good days and bad days | 1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions |

- **[The story, step by step](docs/avl-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `height` | The number of rows. O(1), since every node knows its own. |
| `make_even` | Makes a part even again when one side is two rows higher than the other. O(1). |
| `contains` | Best O(1), average and worst O(log n). |
| `insert` | Insertion: as in any search tree, then the path is checked. O(log n). |
| `delete_key` | Deletion: as in any search tree, a node with two sides takes the next larger key, whose old node is freed instead. Then the path is checked. O(log n). |
| `in_order` | Every key in order: left side, key, right side. O(n). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions
1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 questions
the price: an insertion makes at most two turns, and a deletion at most two in each row, each O(1)
contains, insert and delete: O(log n) on average and at worst; best O(1), when the root is the one sought
space: O(n), two pointers and a height for each key
```

## The operations in code

### `height`

```c
/** The number of rows. O(1), since every node knows its own. */
int height(const AvlTree *tree) {
    return rows(tree->root);
}
```

From [avl_tree.c](src/avl_tree.c).

### `make_even`

```c
/** Makes a part even again when one side is two rows higher than the other. O(1). */
static void make_even(struct node **place) {
    struct node *node = *place;
    int difference = rows(node->left) - rows(node->right);
    if (difference > 1) {
        if (rows(node->left->left) < rows(node->left->right)) {
            turn_left(&node->left);             /* the extra row is on the inside: turn it outside first */
        }
        turn_right(place);
    } else if (difference < -1) {
        if (rows(node->right->right) < rows(node->right->left)) {
            turn_right(&node->right);
        }
        turn_left(place);
    } else {
        measure(node);
    }
}
```

From [avl_tree.c](src/avl_tree.c).

### `contains`

```c
/** Best O(1), average and worst O(log n). */
int contains(const AvlTree *tree, const void *key) {
    const struct node *node = tree->root;
    int c;
    while (node != NULL && (c = compare(tree, key, node->key)) != 0) {
        node = c < 0 ? node->left : node->right;
    }
    return node != NULL;
}
```

From [avl_tree.c](src/avl_tree.c).

### `insert`

```c
/** Insertion: as in any search tree, then the path is checked. O(log n). */
Status insert(AvlTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    Status status = put(tree, place, key);
    back_up(&path);
    return status;
}
```

From [avl_tree.c](src/avl_tree.c).

### `delete_key`

```c
/**
 * Deletion: as in any search tree, a node with two sides takes the next larger key, whose old node is freed
 * instead. Then the path is checked. O(log n).
 */
Status delete_key(AvlTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    struct node *node = *place;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (node->left != NULL && node->right != NULL) {
        path.places[path.length++] = place;
        place = &node->right;
        while ((*place)->left != NULL) {
            path.places[path.length++] = place;
            place = &(*place)->left;
        }
        node->key = (*place)->key;
    }
    take_out(tree, place);
    back_up(&path);
    return STATUS_OK;
}
```

From [avl_tree.c](src/avl_tree.c).

### `in_order`

```c
/** Every key in order: left side, key, right side. O(n). */
void in_order(const AvlTree *tree, VisitFn visit, void *context) {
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

From [avl_tree.c](src/avl_tree.c).

### The functions they use

```c
/** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
static void turn_right(struct node **place) {
    struct node *down = *place, *up = down->left;
    down->left = up->right;
    up->right = down;
    measure(down);
    measure(up);
    *place = up;
}
```

```c
/** The right node comes up, and the top node goes down on its left. */
static void turn_left(struct node **place) {
    struct node *down = *place, *up = down->right;
    down->right = up->left;
    up->left = down;
    measure(down);
    measure(up);
    *place = up;
}
```

```c
/** Puts a new node in an empty place. */
static Status put(AvlTree *tree, struct node **place, const void *key) {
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
/** Frees a node that has at most one side, and puts that side in its place. */
static void take_out(AvlTree *tree, struct node **place) {
    struct node *gone = *place;
    *place = gone->left != NULL ? gone->left : gone->right;
    free(gone);
    tree->size--;
}
```

## The files

| File | What is in it |
| --- | --- |
| [avl_tree.c](src/avl_tree.c) | The AVL tree's operations, written with loops and a remembered path. |
| [avl_tree.h](src/avl_tree.h) | An AVL tree: a binary search tree that keeps itself even. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_avl_tree.c](tests/test_avl_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-avl-tree-v1](../03-avl-tree-v1) | with loops, for one type of element |
| [03-avl-tree-v2](../03-avl-tree-v2) | recursively, for one type of element |
| **03-avl-tree-v3** | with loops, for any type of element (this project) |
| [03-avl-tree-v4](../03-avl-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · Next: [Red-Black Tree](../../trees/04-red-black-tree-v1) · [All projects](../../index.md)
