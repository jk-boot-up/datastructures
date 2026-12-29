# Splay Tree in C++

**Contacts on a phone: whoever you call moves to the top of the tree, so the people you call often are found at once.**

![Splay Tree](docs/images/structure.svg)

A splay tree: a binary search tree that brings every key it is asked for to the top.

Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up by turning the nodes on its path two at a time, which also brings everything else on that path to about half its depth. One search can still take n steps, but m searches together never take more than about m x log2(n), because a long path is cut in half by using it.

Written with one loop on the way down: the tree is taken apart into the keys that are smaller and the keys that are larger, and put together again below the key sought.

The key type needs only <. Two keys are equal when neither is smaller.

## The example

A phone that brings your most-called contacts to the top. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Some contacts are called more than others | you call Ann every day and the plumber once a year |
| Seven contacts | a new contact goes on top, so from Ann to Gus they make one long line |
| Calling Ann | Ann is at the bottom, so the search looks at 7 contacts |
| Calling two others | Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus)) |
| Someone who is not there | contains(Bob) = false, and the last contact looked at, Cat, comes to the top |
| A contact deleted | Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus)))) |
| Any key with an order | SplayTree&lt;Contact>, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103 |
| Good days and bad days | 1,000 contacts typed in from A to Z make a line: calling the first looks at 1000 |

- **[The story, step by step](docs/splay-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the tree? It comes to the top, or else a neighbour does, so this is not a const function. Best O(1), average O(log n), worst O(n). |
| `in_order` | Every key in order, by an in-order walk. While a node has a left side, that side's largest node is made to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n). |

The demo measures it, and prints:

```text
calling everyone once, in a mixed order: best 4, average 14.4, worst 214 contacts looked at
1,000 calls, nine in ten to the same five: best 1, average 3.9, worst 19 contacts looked at
contains, insert and remove: best O(1), average O(log n) over many calls, worst O(n) for a single one
space: O(n), two pointers for each contact and nothing to keep the tree in shape
```

## The operations in code

### `contains`

```cpp
/**
 * Is the key in the tree? It comes to the top, or else a neighbour does, so this is not a const function.
 * Best O(1), average O(log n), worst O(n).
 */
bool contains(const K &key) {
    top = splay(top, key);
    return top != nullptr && !(top->key < key) && !(key < top->key);
}
```

From [splay_tree.hpp](src/splay_tree.hpp).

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

From [splay_tree.hpp](src/splay_tree.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
~SplayTree() {
    while (top != nullptr) {
        if (top->left != nullptr) {
            top = turn_right(top);
        } else {
            Node *right = top->right;
            delete top;
            top = right;
        }
    }
}
```

```cpp
/** Insertion: a neighbour comes to the top, and the new key goes above it. False if it was there. */
bool insert(const K &key) {
    if (contains(key)) {
        return false;
    }
    Node *node = new Node{key};
    if (top != nullptr && key < top->key) {
        node->left = top->left;
        node->right = top;
        top->left = nullptr;
    } else if (top != nullptr) {
        node->left = top;
        node->right = top->right;
        top->right = nullptr;
    }
    top = node;
    count++;
    return true;
}
```

```cpp
/** Removal: the key comes to the top, is taken off, and its two sides are joined. False if it was not there. */
bool remove(const K &key) {
    if (!contains(key)) {
        return false;
    }
    Node *gone = top;
    top = splay(gone->left, key);           /* the largest of the smaller keys, with nothing on its right */
    if (top == nullptr) {
        top = gone->right;
    } else {
        top->right = gone->right;
    }
    delete gone;
    count--;
    return true;
}
```

```cpp
/** Brings a key, or the last one on the way to it, to the top of a part, and returns the new top. */
static Node *splay(Node *node, const K &key) {
    if (node == nullptr) {
        return nullptr;
    }
    Node *smaller = nullptr, *larger = nullptr;         /* the two trees that are being collected */
    Node **smaller_end = &smaller, **larger_end = &larger;
    while (true) {
        if (key < node->key && node->left != nullptr) {
            if (key < node->left->key) {
                node = turn_right(node);    /* twice to the left: this turn is what halves the path */
                if (node->left == nullptr) {
                    break;
                }
            }
            *larger_end = node;             /* the node and its right side are larger than the key */
            larger_end = &node->left;
            node = node->left;
        } else if (node->key < key && node->right != nullptr) {
            if (node->right->key < key) {
                node = turn_left(node);
                if (node->right == nullptr) {
                    break;
                }
            }
            *smaller_end = node;
            smaller_end = &node->right;
            node = node->right;
        } else {
            break;
        }
    }
    *smaller_end = node->left;
    *larger_end = node->right;
    node->left = smaller;
    node->right = larger;
    return node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a phone that keeps the contacts you call most at the top. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [splay_tree.hpp](src/splay_tree.hpp) | A splay tree: a binary search tree that brings every key it is asked for to the top. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_splay_tree.cpp](tests/test_splay_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-splay-tree-v1](../05-splay-tree-v1) | with loops, for one type of element |
| [05-splay-tree-v2](../05-splay-tree-v2) | recursively, for one type of element |
| **05-splay-tree-v3** | with loops, for any type of element (this project) |
| [05-splay-tree-v4](../05-splay-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Red-Black Tree](../../trees/04-red-black-tree-v1) · Next: [Treap](../../trees/06-treap-v1) · [All projects](../../index.md)
