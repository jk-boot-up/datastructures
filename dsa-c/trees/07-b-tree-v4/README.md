# B-Tree in C

**A library's cards in drawers: walking to a drawer is slow and reading its cards is quick, so each drawer holds many.**

![B-Tree](docs/images/structure.svg)

A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.

When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few rows and wide nodes. Here a node holds up to most keys in order, and between any two of them is the way down to the keys that lie between those two.

A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its lowest nodes are always in the same row. Every node but the top one is kept nearly half full or more, so there are never more than about log2(n) / log2(most / 2) rows.

Written recursively, with one call for each row. A node is made ready before going down into it, so nothing has to be put right on the way back.

The tree stores the addresses of the keys, which the caller keeps, and orders them with the caller's comparison function.

## The example

A library catalogue stored in drawers, many cards per drawer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A room full of drawers | a library has a card for every book, in order of the book's number, in drawers along the walls |
| The first drawer | our drawers are small, with room for 3 cards: [10 20 30] |
| A full drawer is split | card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer |
| The catalogue grows at the top | 50: ([10] 20 [30 40 50]) |
| Finding a card | contains 70: yes, after opening 3 drawers |
| Cards taken out | without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100])) |
| Any key with an order | a tree of structs, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma |
| Good days and bad days | 1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened |

- **[The story, step by step](docs/b-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `height` | The number of rows, the same on every way down. O(log n). |
| `place_of` | The place of the first key that is not smaller than the one sought, by halving. O(log most). |
| `contains` | O(log n) keys compared, in at most one node of each row. |
| `insert` | Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. |
| `delete_key` | Deletion: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is then deleted instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes. |
| `in_order` | Every key in order: what is below on the left of each key, then the key itself. O(n). |

The demo measures it, and prints:

```text
1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened
1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened
contains, insert and delete: best O(1), average and worst O(log n), whatever order the cards arrive in
space: O(n), and every drawer but the top one is always about half full or more
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `height`

```c
/** The number of rows, the same on every way down. O(log n). */
int height(const BTree *tree) {
    int rows = 1;
    for (const struct node *node = tree->root; node->below != NULL; node = node->below[0]) {
        rows++;
    }
    return rows;
}
```

From [b_tree.c](src/b_tree.c).

### `place_of`

```c
/** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
static int place_of(const BTree *tree, const struct node *node, const void *key) {
    int from = 0, to = node->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, node->keys[middle], key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

From [b_tree.c](src/b_tree.c).

### `contains`

```c
/** O(log n) keys compared, in at most one node of each row. */
int contains(const BTree *tree, const void *key) {
    return is_in(tree, tree->root, key);
}
```

From [b_tree.c](src/b_tree.c).

### `insert`

```c
/** Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. */
Status insert(BTree *tree, const void *key) {
    if (tree->root->count == tree->most) {      /* the only way the tree gets a new row */
        struct node *top = new_node(tree->most, 0);
        if (top == NULL) {
            return STATUS_NO_MEMORY;
        }
        top->below[0] = tree->root;
        if (split(tree, top, 0) != STATUS_OK) {
            free_node(top);
            return STATUS_NO_MEMORY;
        }
        tree->root = top;
    }
    return insert_below_top(tree, tree->root, key);
}
```

From [b_tree.c](src/b_tree.c).

### `delete_key`

```c
/**
 * Deletion: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is
 * then deleted instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes.
 */
Status delete_key(BTree *tree, const void *key) {
    Status status = delete_below(tree, tree->root, key);
    if (tree->root->count == 0 && tree->root->below != NULL) {      /* the only way the tree loses a row */
        struct node *gone = tree->root;
        tree->root = gone->below[0];
        free_node(gone);
    }
    return status;
}
```

From [b_tree.c](src/b_tree.c).

### `in_order`

```c
/** Every key in order: what is below on the left of each key, then the key itself. O(n). */
void in_order(const BTree *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}
```

From [b_tree.c](src/b_tree.c).

### The functions they use

```c
/** Recursive in every version: the tree has too few rows for that to matter. */
static void free_part(struct node *node) {
    if (node != NULL) {
        for (int i = 0; node->below != NULL && i <= node->count; i++) {
            free_part(node->below[i]);
        }
        free_node(node);
    }
}
```

```c
/** Puts a node at place i. Call it after insert_key, when count has already gone up. */
static void insert_below(struct node *node, int i, struct node *part) {
    for (int j = node->count; j > i; j--) {
        node->below[j] = node->below[j - 1];
    }
    node->below[i] = part;
}
```

```c
/** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
static Status split(const BTree *tree, struct node *above, int i) {
    int half = tree->most / 2;
    struct node *full = above->below[i];
    struct node *right = new_node(tree->most, full->below == NULL);
    if (right == NULL) {
        return STATUS_NO_MEMORY;
    }
    for (int j = 0; j < half; j++) {
        right->keys[j] = full->keys[half + 1 + j];
    }
    for (int j = 0; full->below != NULL && j <= half; j++) {
        right->below[j] = full->below[half + 1 + j];
    }
    right->count = full->count = half;
    insert_key(above, i, full->keys[half]);
    insert_below(above, i + 1, right);
    return STATUS_OK;
}
```

```c
/** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
static void join(struct node *above, int i) {
    struct node *left = above->below[i];
    left->keys[left->count++] = remove_key(above, i);
    struct node *right = remove_below(above, i + 1);
    for (int j = 0; j < right->count; j++) {
        left->keys[left->count + j] = right->keys[j];
    }
    for (int j = 0; left->below != NULL && j <= right->count; j++) {
        left->below[left->count + j] = right->below[j];
    }
    left->count += right->count;
    free_node(right);
}
```

## The files

| File | What is in it |
| --- | --- |
| [b_tree.c](src/b_tree.c) | The B-tree's operations, written recursively. |
| [b_tree.h](src/b_tree.h) | A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a library catalogue: cards in drawers, and as few drawers to open as possible. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_b_tree.c](tests/test_b_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-b-tree-v1](../07-b-tree-v1) | with loops, for one type of element |
| [07-b-tree-v2](../07-b-tree-v2) | recursively, for one type of element |
| [07-b-tree-v3](../07-b-tree-v3) | with loops, for any type of element |
| **07-b-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Treap](../../trees/06-treap-v1) · Next: [B+ Tree](../../trees/08-b-plus-tree-v1) · [All projects](../../index.md)
