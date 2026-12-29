# Binary Search Tree in C++

**The game of higher or lower as a tree: each question throws away half of the numbers.**

![Binary Search Tree](docs/images/structure.svg)

A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.

Comparing a key with one node says which side it must be on, so a search goes down one path and never looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys arrive in a mixed order, but n when they arrive sorted, because then every key goes to the same side.

The key type needs only <. Two keys are equal when neither is smaller.

## The example

A guessing game: higher or lower?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Higher or lower? | a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes |
| Questions in a tree | 50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right |
| Playing the game | contains(37) = true: lower than 50, higher than 25, found: 3 questions |
| All in order | left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87 |
| Numbers taken out | 12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87)) |
| Any key with an order | BinarySearchTree&lt;Guess>, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben |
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
| `contains` | Is the key in the tree? Best O(1), average O(log n), worst O(n). |
| `insert` | Insertion: the search shows the empty place where the key belongs. False if it was there. Average O(log n), worst O(n). |
| `remove` | Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next larger key, the smallest on its right, and that key's old node is removed instead. False if the key was not there. Average O(log n), worst O(n). |
| `min` | The smallest key: as far left as possible. O(height). |
| `max` | The largest key: as far right as possible. O(height). |
| `in_order` | Every key in order, by an in-order walk. While a node has a left side, that side's largest node is made to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n). |

The demo measures it, and prints:

```text
1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 questions
1,000 numbers that arrived sorted: best 1, average 500.5, worst 1000 questions
contains, insert and remove: O(height), which is O(log n) on average and O(n) at worst
space: O(n), two pointers for each key
```

## The operations in code

### `contains`

```cpp
/** Is the key in the tree? Best O(1), average O(log n), worst O(n). */
bool contains(const K &key) const {
    const Node *node = top;
    while (node != nullptr) {
        if (key < node->key) {
            node = node->left;
        } else if (node->key < key) {
            node = node->right;
        } else {
            return true;
        }
    }
    return false;
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### `insert`

```cpp
/** Insertion: the search shows the empty place where the key belongs. False if it was there. Average O(log n), worst O(n). */
bool insert(const K &key) {
    Node **place = find(&top, key);
    if (*place != nullptr) {
        return false;
    }
    *place = new Node{key};
    count++;
    return true;
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### `remove`

```cpp
/**
 * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next
 * larger key, the smallest on its right, and that key's old node is removed instead. False if the key was
 * not there. Average O(log n), worst O(n).
 */
bool remove(const K &key) {
    Node **place = find(&top, key);
    if (*place == nullptr) {
        return false;
    }
    if ((*place)->left != nullptr && (*place)->right != nullptr) {
        Node *node = *place;
        place = smallest(&node->right);
        node->key = (*place)->key;
    }
    Node *gone = *place;
    *place = gone->left != nullptr ? gone->left : gone->right;
    delete gone;
    count--;
    return true;
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### `min`

```cpp
/** The smallest key: as far left as possible. O(height). */
const K &min() const {
    const Node *node = checked_root();
    while (node->left != nullptr) {
        node = node->left;
    }
    return node->key;
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### `max`

```cpp
/** The largest key: as far right as possible. O(height). */
const K &max() const {
    const Node *node = checked_root();
    while (node->right != nullptr) {
        node = node->right;
    }
    return node->key;
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### `in_order`

```cpp
/**
 * Every key in order, by an in-order walk. While a node has a left side, that side's largest node is made to
 * point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n).
 */
void in_order(Visit visit, void *context) {
    Node *node = top;
    while (node != nullptr) {
        if (node->left != nullptr) {
            Node *back = node->left;
            while (back->right != nullptr && back->right != node) {
                back = back->right;
            }
            if (back->right == nullptr) {
                back->right = node;
                node = node->left;
                continue;
            }
            back->right = nullptr;
        }
        visit(node->key, context);
        node = node->right;
    }
}
```

From [binary_search_tree.hpp](src/binary_search_tree.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
~BinarySearchTree() {
    while (top != nullptr) {
        if (top->left != nullptr) {
            Node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            Node *right = top->right;
            delete top;
            top = right;
        }
    }
}
```

```cpp
/** The address of the pointer to the key's node, or of the empty pointer where the key belongs. */
static Node **find(Node **place, const K &key) {
    while (*place != nullptr) {
        if (key < (*place)->key) {
            place = &(*place)->left;
        } else if ((*place)->key < key) {
            place = &(*place)->right;
        } else {
            break;
        }
    }
    return place;
}
```

## The files

| File | What is in it |
| --- | --- |
| [binary_search_tree.hpp](src/binary_search_tree.hpp) | A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a guessing game, higher or lower, and the tree that its questions make. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binary_search_tree.cpp](tests/test_binary_search_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-binary-search-tree-v1](../02-binary-search-tree-v1) | with loops, for one type of element |
| [02-binary-search-tree-v2](../02-binary-search-tree-v2) | recursively, for one type of element |
| **02-binary-search-tree-v3** | with loops, for any type of element (this project) |
| [02-binary-search-tree-v4](../02-binary-search-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Binary Tree](../../trees/01-binary-tree-v1) · Next: [AVL Tree](../../trees/03-avl-tree-v1) · [All projects](../../index.md)
