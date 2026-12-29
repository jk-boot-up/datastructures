# B+ Tree in C++

**A bank's payments by day: every payment lies in the lowest row, and each page leads on to the next one.**

![B+ Tree](docs/images/structure.svg)

A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next.

The pages above hold only signposts: keys that say which page to open. To read everything between two keys, go down once to the first, and then simply read on from page to page. A B-tree would have to climb up and down between its rows for that.

A full page is split in two. When it is one of the lowest, a copy of the first key of its right half goes up as a signpost, and the entry itself stays below.

Written with loops. A page is made ready before going down into it, so nothing has to be put right on the way back.

The key type needs <, and both types need a default value, for the places that are not used yet.

## The example

Bank transactions between two dates, read in order. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Everything from this day to that day | a bank keeps every payment under its day of the year, 1 to 365 |
| Pages, and signposts to pages | our pages are small, with room for 3 payments: [5 12 20] |
| More payments | (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70])) |
| One day | get(41) finds train, after opening 3 pages, one in each row |
| From day 30 to day 60 | 33 bread, 36 rent, 41 train, 48 lamp, 54 soap |
| A payment taken back | without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70])) |
| Any key with an order, and any value | BPlusTree&lt;Day, int>: 2 payments in March, 760 in total |
| Good days and bad days | 1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened |

- **[The story, step by step](docs/b-plus-tree-v3-explained.md)**, with a picture for each step and what the demo prints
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
| `get` | The value that belongs to a key, or nullptr. O(log n): always one page in each row. |
| `range` | Shows a visitor every entry from one key to another, both included, in order, and returns how many there were. O(log n) to find the first, and then one page after another. |
| `put` | Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages. True if the key is new. |
| `remove` | Removal, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on the way that hold the fewest keys allowed get one more first. O(log n) pages. False if the key was not there. |

The demo measures it, and prints:

```text
1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened
get, put and remove: O(log n) in every case, since the entries are always in the lowest row
a range of m entries: O(log n + m)
space: O(n) for the entries, and a few signposts more
```

## The operations in code

### `height`

```cpp
/** The number of rows, the same on every way down. O(log n). */
int height() const {
    int rows = 1;
    for (const Node *node = top; !node->leaf; node = node->below[0]) {
        rows++;
    }
    return rows;
}
```

From [b_plus_tree.hpp](src/b_plus_tree.hpp).

### `get`

```cpp
/** The value that belongs to a key, or nullptr. O(log n): always one page in each row. */
const V *get(const K &key) const {
    const Node *leaf = leaf_for(top, key);
    int i = place_of(leaf, key);
    return is_at(leaf, i, key) ? &leaf->values[i] : nullptr;
}
```

From [b_plus_tree.hpp](src/b_plus_tree.hpp).

### `range`

```cpp
/**
 * Shows a visitor every entry from one key to another, both included, in order, and returns how many there
 * were. O(log n) to find the first, and then one page after another.
 */
int range(const K &from, const K &to, Visit visit, void *context) const {
    int found = 0;
    const Node *leaf = leaf_for(top, from);
    for (int i = place_of(leaf, from); leaf != nullptr; leaf = leaf->next, i = 0) {
        for (; i < leaf->count; i++, found++) {
            if (to < leaf->keys[i]) {
                return found;
            }
            visit(leaf->keys[i], leaf->values[i], context);
        }
    }
    return found;
}
```

From [b_plus_tree.hpp](src/b_plus_tree.hpp).

### `put`

```cpp
/**
 * Stores a value under a key, in place of the one it had. Full pages on the way are split. O(log n) pages.
 * True if the key is new.
 */
bool put(const K &key, const V &value) {
    if (top->count == most) {               /* the only way the tree gets a new row */
        Node *higher = new Node(most, false);
        higher->below[0] = top;
        top = higher;
        split(top, 0);
    }
    Node *node = top;
    while (!node->leaf) {
        int i = way_for(node, key);
        if (node->below[i]->count == most) {
            split(node, i);
            i = way_for(node, key);         /* there is one signpost more now */
        }
        node = node->below[i];
    }
    return put_on_leaf(node, key, value);
}
```

From [b_plus_tree.hpp](src/b_plus_tree.hpp).

### `remove`

```cpp
/**
 * Removal, from the lowest row. A signpost with the same key may stay: it still points the right way. Pages on
 * the way that hold the fewest keys allowed get one more first. O(log n) pages. False if the key was not there.
 */
bool remove(const K &key) {
    Node *node = top;
    while (!node->leaf) {
        int i = way_for(node, key);
        if (node->below[i]->count == fewest) {
            refill(node, i);
            i = way_for(node, key);         /* the signposts may have changed */
        }
        node = node->below[i];
    }
    bool removed = remove_from_leaf(node, key);
    if (top->count == 0 && !top->leaf) {    /* the only way the tree loses a row */
        Node *gone = top;
        top = gone->below[0];
        gone->below[0] = nullptr;
        delete gone;
    }
    return removed;
}
```

From [b_plus_tree.hpp](src/b_plus_tree.hpp).

### The functions they use

```cpp
/** Moves the keys from place i on, and on a leaf their values, to make a gap for one more. */
void make_room(int i) {
    for (int j = count; j > i; j--) {
        keys[j] = keys[j - 1];
        if (leaf) {
            values[j] = values[j - 1];
        }
    }
    count++;
}
```

```cpp
/** Puts a signpost at place i, and the page it points to on its right. */
void insert_sign(int i, const K &key, Node *right) {
    make_room(i);
    keys[i] = key;
    for (int j = count; j > i + 1; j--) {
        below[j] = below[j - 1];
    }
    below[i + 1] = right;
}
```

```cpp
/** most is the most keys on one page: an odd number, 3 or more. */
explicit BPlusTree(int most) : most(most), fewest(most / 2) {
    if (most < 3 || most % 2 == 0) {
        throw std::invalid_argument("a page must hold an odd number of keys, 3 or more");
    }
    top = new Node(most, true);
}
```

```cpp
/** On a leaf: the place of the first key that is not smaller than the one sought, by halving. */
static int place_of(const Node *leaf, const K &key) {
    int from = 0, to = leaf->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (leaf->keys[middle] < key) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

## The files

| File | What is in it |
| --- | --- |
| [b_plus_tree.hpp](src/b_plus_tree.hpp) | A B+ tree: a B-tree that keeps all its entries in the lowest row, where every page points to the next. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a bank that is asked for every payment between two days of the year. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_b_plus_tree.cpp](tests/test_b_plus_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [08-b-plus-tree-v1](../08-b-plus-tree-v1) | with loops, for one type of element |
| [08-b-plus-tree-v2](../08-b-plus-tree-v2) | recursively, for one type of element |
| **08-b-plus-tree-v3** | with loops, for any type of element (this project) |
| [08-b-plus-tree-v4](../08-b-plus-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [B-Tree](../../trees/07-b-tree-v1) · Next: [Trie](../../trees/09-trie-v1) · [All projects](../../index.md)
