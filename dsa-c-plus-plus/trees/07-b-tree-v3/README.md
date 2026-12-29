# B-Tree in C++

**A library's cards in drawers: walking to a drawer is slow and reading its cards is quick, so each drawer holds many.**

![B-Tree](docs/images/structure.svg)

A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.

When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few rows and wide nodes. Here a node holds up to most keys in order, and between any two of them is the way down to the keys that lie between those two.

A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its lowest nodes are always in the same row. Every node but the top one is kept nearly half full or more, so there are never more than about log2(n) / log2(most / 2) rows.

Written with loops that go down once. A node is made ready before going down into it, so nothing has to be put right on the way back.

The key type needs < and a default value, for the places that are not used yet.

## The example

A library catalogue stored in drawers, many cards per drawer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A room full of drawers | a library has a card for every book, in order of the book's number, in drawers along the walls |
| The first drawer | our drawers are small, with room for 3 cards: [10 20 30] |
| A full drawer is split | card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer |
| The catalogue grows at the top | 50: ([10] 20 [30 40 50]) |
| Finding a card | contains(70) = true after opening 3 drawers |
| Cards taken out | without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100])) |
| Any key with an order | BTree&lt;Book>, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma |
| Good days and bad days | 1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened |

- **[The story, step by step](docs/b-tree-v3-explained.md)**, with a picture for each step and what the demo prints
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
| `contains` | Is the key in the tree? O(log n) keys compared, in at most one node of each row. |
| `insert` | Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes. False if the key was there. |
| `remove` | Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is then removed instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes. False if the key was not there. |
| `in_order` | Every key in order: what is below on the left of each key, then the key itself. O(n). |
| `place_of` | The place of the first key that is not smaller than the one sought, by halving. O(log most). |

The demo measures it, and prints:

```text
1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened
1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened
contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in
space: O(n), and every drawer but the top one is always about half full or more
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

From [b_tree.hpp](src/b_tree.hpp).

### `contains`

```cpp
/** Is the key in the tree? O(log n) keys compared, in at most one node of each row. */
bool contains(const K &key) const {
    const Node *node = top;
    while (true) {
        int i = place_of(node, key);
        if (is_at(node, i, key)) {
            return true;
        }
        if (node->leaf) {
            return false;
        }
        node = node->below[i];
    }
}
```

From [b_tree.hpp](src/b_tree.hpp).

### `insert`

```cpp
/**
 * Insertion: always into the lowest row, and full nodes on the way there are split. O(log n) nodes.
 * False if the key was there.
 */
bool insert(const K &key) {
    if (top->count == most) {               /* the only way the tree gets a new row */
        Node *higher = new Node(most, false);
        higher->below[0] = top;
        top = higher;
        split(top, 0);
    }
    Node *node = top;
    while (true) {
        int i = place_of(node, key);
        if (is_at(node, i, key)) {
            return false;
        }
        if (node->leaf) {
            node->insert_key(i, key);
            total++;
            return true;
        }
        if (node->below[i]->count == most) {
            split(node, i);                 /* a new key is now at place i: look at this node again */
        } else {
            node = node->below[i];
        }
    }
}
```

From [b_tree.hpp](src/b_tree.hpp).

### `remove`

```cpp
/**
 * Removal: always from the lowest row. A key higher up is replaced by the next smaller or larger one, which is
 * then removed instead. Nodes on the way that hold the fewest keys allowed get one more first. O(log n) nodes.
 * False if the key was not there.
 */
bool remove(const K &key) {
    bool removed = remove(top, key);
    if (top->count == 0 && !top->leaf) {    /* the only way the tree loses a row */
        Node *gone = top;
        top = gone->below[0];
        gone->below[0] = nullptr;
        delete gone;
    }
    return removed;
}
```

From [b_tree.hpp](src/b_tree.hpp).

### `in_order`

```cpp
/** Every key in order: what is below on the left of each key, then the key itself. O(n). */
void in_order(Visit visit, void *context) const {
    const Node *path[MOST_ROWS] = {top};
    int next[MOST_ROWS] = {0};              /* the next key to visit in each node of the path */
    int row = 0;
    while (row >= 0) {
        const Node *node = path[row];
        if (!node->leaf) {                  /* down on the left of the next key, as far as possible */
            path[row + 1] = node->below[next[row]];
            next[++row] = 0;
            continue;
        }
        for (int i = 0; i < node->count; i++) {
            visit(node->keys[i], context);
        }
        row--;
        while (row >= 0 && next[row] == path[row]->count) {
            row--;                          /* this node is finished */
        }
        if (row >= 0) {
            visit(path[row]->keys[next[row]++], context);
        }
    }
}
```

From [b_tree.hpp](src/b_tree.hpp).

### `place_of`

```cpp
/** The place of the first key that is not smaller than the one sought, by halving. O(log most). */
static int place_of(const Node *node, const K &key) {
    int from = 0, to = node->count;
    while (from < to) {
        int middle = (from + to) / 2;
        if (node->keys[middle] < key) {
            from = middle + 1;
        } else {
            to = middle;
        }
    }
    return from;
}
```

From [b_tree.hpp](src/b_tree.hpp).

### The functions they use

```cpp
/** most is the most keys in one node: an odd number, 3 or more. */
explicit BTree(int most) : most(most), fewest(most / 2) {
    if (most < 3 || most % 2 == 0) {
        throw std::invalid_argument("a node must hold an odd number of keys, 3 or more");
    }
    top = new Node(most, true);
}
```

```cpp
/** Splits the full node at place i below another: its larger half moves to a new node, and its middle key goes up. */
void split(Node *above, int i) {
    Node *full = above->below[i];
    Node *right = new Node(most, full->leaf);
    for (int j = 0; j < fewest; j++) {
        right->keys[j] = full->keys[fewest + 1 + j];
    }
    for (int j = 0; !full->leaf && j <= fewest; j++) {
        right->below[j] = full->below[fewest + 1 + j];
    }
    right->count = full->count = fewest;
    above->insert_key(i, full->keys[fewest]);
    above->insert_below(i + 1, right);
}
```

```cpp
/** Joins the nodes on both sides of key i, with that key between them. Both hold the fewest keys allowed. */
static void join(Node *above, int i) {
    Node *left = above->below[i];
    left->keys[left->count++] = above->remove_key(i);
    Node *right = above->remove_below(i + 1);
    for (int j = 0; j < right->count; j++) {
        left->keys[left->count + j] = right->keys[j];
    }
    for (int j = 0; !left->leaf && j <= right->count; j++) {
        left->below[left->count + j] = right->below[j];
        right->below[j] = nullptr;
    }
    left->count += right->count;
    delete right;
}
```

```cpp
/** Gives the node at place i one more key: from a neighbour if one has a key to spare, or else by joining two nodes. */
void refill(Node *above, int i) const {
    Node *node = above->below[i];
    if (i > 0 && above->below[i - 1]->count > fewest) {
        Node *left = above->below[i - 1];
        node->insert_key(0, above->keys[i - 1]);
        above->keys[i - 1] = left->remove_key(left->count - 1);
        if (!node->leaf) {
            node->insert_below(0, left->below[left->count + 1]);
        }
    } else if (i < above->count && above->below[i + 1]->count > fewest) {
        Node *right = above->below[i + 1];
        node->insert_key(node->count, above->keys[i]);
        above->keys[i] = right->remove_key(0);
        if (!node->leaf) {
            node->below[node->count] = right->remove_below(0);
        }
    } else {
        join(above, i < above->count ? i : i - 1);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [b_tree.hpp](src/b_tree.hpp) | A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a library catalogue: cards in drawers, and as few drawers to open as possible. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_b_tree.cpp](tests/test_b_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-b-tree-v1](../07-b-tree-v1) | with loops, for one type of element |
| [07-b-tree-v2](../07-b-tree-v2) | recursively, for one type of element |
| **07-b-tree-v3** | with loops, for any type of element (this project) |
| [07-b-tree-v4](../07-b-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Treap](../../trees/06-treap-v1) · Next: [B+ Tree](../../trees/08-b-plus-tree-v1) · [All projects](../../index.md)
