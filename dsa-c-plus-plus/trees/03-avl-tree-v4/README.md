# AVL Tree in C++

**A search tree that turns a little whenever one side gets too deep, so it never becomes a long line.**

![AVL Tree](docs/images/structure.svg)

An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors, Adelson-Velsky and Landis.

At every node the left and right sides may differ in height by one row at most. An insertion or a removal can break that rule only on the path it took, so on the way back up each node on the path is checked, and turned if one side has become two rows higher. The tree therefore never has more than about 1.44 x log2(n) rows, whatever order the keys arrive in.

Written recursively, the way back up costs nothing extra: each call checks its own node after the call below it returns.

The key type needs only <. Two keys are equal when neither is smaller.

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
| Any key with an order | AvlTree&lt;Player>, ordered by name: Ann (31), Ben (9), Cat (54) |
| Good days and bad days | 1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions |

- **[The story, step by step](docs/avl-tree-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `contains` | Is the key in the tree? Best O(1), average and worst O(log n). |
| `insert` | Insertion: as in any search tree, then the path is checked. False if the key was there. O(log n). |
| `remove` | Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is removed instead. Then the path is checked. False if the key was not there. O(log n). |
| `in_order` | Every key in order, by an in-order walk. O(n). |
| `make_even` | Makes a part even again when one side is two rows higher than the other. O(1). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 questions
1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 questions
the price: an insertion makes at most two turns, and a removal at most two in each row, each O(1)
contains, insert and remove: O(log n) on average and at worst; best O(1), when the root is the one sought
space: O(n), two pointers and a height for each key
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `height`

```cpp
/** The number of rows. O(1), since every node knows its own. */
int height() const {
    return height(top);
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### `contains`

```cpp
/** Is the key in the tree? Best O(1), average and worst O(log n). */
bool contains(const K &key) const {
    return contains(top, key);
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### `insert`

```cpp
/** Insertion: as in any search tree, then the path is checked. False if the key was there. O(log n). */
bool insert(const K &key) {
    return insert(top, key);
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### `remove`

```cpp
/**
 * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
 * removed instead. Then the path is checked. False if the key was not there. O(log n).
 */
bool remove(const K &key) {
    return remove(top, key);
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### `in_order`

```cpp
/** Every key in order, by an in-order walk. O(n). */
void in_order(Visit visit, void *context) const {
    in_order(top, visit, context);
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### `make_even`

```cpp
/** Makes a part even again when one side is two rows higher than the other. O(1). */
static void make_even(Node *&place) {
    int difference = height(place->left) - height(place->right);
    if (difference > 1) {
        if (height(place->left->left) < height(place->left->right)) {
            turn_left(place->left);         /* the extra row is on the inside: turn it outside first */
        }
        turn_right(place);
    } else if (difference < -1) {
        if (height(place->right->right) < height(place->right->left)) {
            turn_right(place->right);
        }
        turn_left(place);
    } else {
        measure(place);
    }
}
```

From [avl_tree.hpp](src/avl_tree.hpp).

### The functions they use

```cpp
/** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
static void turn_right(Node *&place) {
    Node *down = place, *up = down->left;
    down->left = up->right;
    up->right = down;
    measure(down);
    measure(up);
    place = up;
}
```

```cpp
/** The right node comes up, and the top node goes down on its left. */
static void turn_left(Node *&place) {
    Node *down = place, *up = down->right;
    down->right = up->left;
    up->left = down;
    measure(down);
    measure(up);
    place = up;
}
```

```cpp
/** Takes the smallest key out of a part that is not empty, and returns it. */
K remove_smallest(Node *&place) {
    if (place->left == nullptr) {
        K key = place->key;
        take_out(place);
        return key;
    }
    K key = remove_smallest(place->left);
    make_even(place);
    return key;
}
```

## The files

| File | What is in it |
| --- | --- |
| [avl_tree.hpp](src/avl_tree.hpp) | An AVL tree: a binary search tree that keeps itself even. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_avl_tree.cpp](tests/test_avl_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-avl-tree-v1](../03-avl-tree-v1) | with loops, for one type of element |
| [03-avl-tree-v2](../03-avl-tree-v2) | recursively, for one type of element |
| [03-avl-tree-v3](../03-avl-tree-v3) | with loops, for any type of element |
| **03-avl-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Binary Search Tree](../../trees/02-binary-search-tree-v1) · Next: [Red-Black Tree](../../trees/04-red-black-tree-v1) · [All projects](../../index.md)
