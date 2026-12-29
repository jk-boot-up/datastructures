# B+ Tree in C

**A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one.**

![B+ Tree](docs/images/structure.svg)

A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.

The pages above hold only signposts: keys that say which page to open. To read everything between two keys, go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and down between its rows for that.

A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up as a signpost, and the entry itself stays below.

Going down is written recursively, with one call for each row. Reading along the lowest row is a loop even here, because a call for every page would need a call stack as long as the range.

The tree stores the addresses of the keys and values, which the caller keeps, and orders the keys with the caller's comparison function. A signpost may still use the address of a key that was deleted.

## The example

Bank transactions between two dates, read in order. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everything from this day to that day | a bank keeps every payment under its day of the year, 1 to 365 |
| Pages, and signposts to pages | our pages are small, with room for 3 payments: [5 12 20] |
| More payments | (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70])) |
| One day | get 41: train, after opening 3 pages, one in each row |
| From day 30 to day 60 | 33 bread, 36 rent, 41 train, 48 lamp, 54 soap |
| A payment taken back | without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70])) |
| Any key with an order, and any value | structs as keys and numbers as values: 2 payments in March, 760 in total |
| Good days and bad days | 1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened |

- **[The story, step by step](docs/b-plus-tree-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `get` | The value that belongs to a key. O(log n): always one page in each row. |
| `put` | Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. |
| `delete_key` | Deletion, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages. |
| `range` | Shows a visitor every entry from one key to another, both included, in order, and returns how many there were. O(log n) to find the first, and then one page after another. |

The demo measures it, and prints:

```text
1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened
get, put and delete: O(log n) in every case, since the entries are always in the lowest row
a range of m entries: O(log n + m)
space: O(n) for the entries, and a few signposts more
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `height`

```c
/** The number of rows, the same on every way down. O(log n). */
int height(const BPlusTree *tree) {
    int rows = 1;
    for (const struct node *node = tree->root; node->below != NULL; node = node->below[0]) {
        rows++;
    }
    return rows;
}
```

From [b_plus_tree.c](src/b_plus_tree.c).

### `get`

```c
/** The value that belongs to a key. O(log n): always one page in each row. */
Status get(const BPlusTree *tree, const void *key, const void **value) {
    const struct node *leaf = leaf_for(tree, tree->root, key);
    int i = place_of(tree, leaf, key);
    if (!is_at(tree, leaf, i, key)) {
        return STATUS_NOT_FOUND;
    }
    *value = leaf->values[i];
    return STATUS_OK;
}
```

From [b_plus_tree.c](src/b_plus_tree.c).

### `put`

```c
/** Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. */
Status put(BPlusTree *tree, const void *key, const void *value) {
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
    return put_below(tree, tree->root, key, value);
}
```

From [b_plus_tree.c](src/b_plus_tree.c).

### `delete_key`

```c
/**
 * Deletion, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on
 * the way that hold the fewest keys allowed get one more first. O(log n) pages.
 */
Status delete_key(BPlusTree *tree, const void *key) {
    Status status = delete_below(tree, tree->root, key);
    if (tree->root->count == 0 && tree->root->below != NULL) {      /* the only way the tree loses a row */
        struct node *gone = tree->root;
        tree->root = gone->below[0];
        free_node(gone);
    }
    return status;
}
```

From [b_plus_tree.c](src/b_plus_tree.c).

### `range`

```c
/**
 * Shows a visitor every entry from one key to another, both included, in order, and returns how many there were.
 * O(log n) to find the first, and then one page after another.
 */
int range(const BPlusTree *tree, const void *from, const void *to, VisitFn visit, void *context) {
    int found = 0;
    const struct node *leaf = leaf_for(tree, tree->root, from);
    for (int i = place_of(tree, leaf, from); leaf != NULL; leaf = leaf->next, i = 0) {
        for (; i < leaf->count; i++, found++) {
            if (compare(tree, leaf->keys[i], to) > 0) {
                return found;
            }
            visit(leaf->keys[i], leaf->values[i], context);
        }
    }
    return found;
}
```

From [b_plus_tree.c](src/b_plus_tree.c).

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
/** In the lowest row: the place of the first key that is not smaller than the one sought, by halving. */
static int place_of(const BPlusTree *tree, const struct node *leaf, const void *key) {
    int from = 0, to = leaf->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, leaf->keys[middle], key) < 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

```c
/** On a page of signposts: which page to open for a key. It is right of every signpost that is not larger. */
static int way_for(const BPlusTree *tree, const struct node *node, const void *key) {
    int from = 0, to = node->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (compare(tree, node->keys[middle], key) <= 0) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

```c
/** Moves the keys from place i on, and in the lowest row their values, to make a gap for one more. */
static void make_room(struct node *node, int i) {
    for (int j = node->count; j > i; j--) {
        node->keys[j] = node->keys[j - 1];
        if (node->values != NULL) {
            node->values[j] = node->values[j - 1];
        }
    }
    node->count++;
}
```

## The files

| File | What is in it |
| --- | --- |
| [b_plus_tree.c](src/b_plus_tree.c) | The B+ tree's operations, going down recursively. |
| [b_plus_tree.h](src/b_plus_tree.h) | A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a bank that is asked for every payment between two days of the year. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_b_plus_tree.c](tests/test_b_plus_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [08-b-plus-tree-v1](../08-b-plus-tree-v1) | with loops, for one type of element |
| [08-b-plus-tree-v2](../08-b-plus-tree-v2) | recursively, for one type of element |
| [08-b-plus-tree-v3](../08-b-plus-tree-v3) | with loops, for any type of element |
| **08-b-plus-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [B-Tree](../../trees/07-b-tree-v1) · Next: [Trie](../../trees/09-trie-v1) · [All projects](../../index.md)
