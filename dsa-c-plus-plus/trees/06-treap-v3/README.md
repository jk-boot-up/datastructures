# Treap in C++

**Tickets come in order, which is bad for a search tree, so each ticket draws a random number that decides its height.**

![Treap](docs/images/structure.svg)

A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.

Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only one possible shape, the one a plain search tree would have if the keys had arrived in the order of their numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever order the keys really arrived in.

Insertion splits a part in two, the smaller and the larger keys, and removal merges two parts. Both are written with a loop that goes down once.

The key type needs only <. Two keys are equal when neither is smaller.

## The example

A queue of tickets where a coin toss keeps the line balanced. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Tickets come in order | a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly |
| A number out of a hat | so every ticket also draws a number, and a higher number goes above a lower one |
| A new ticket | ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left |
| A lucky draw | ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left |
| A ticket is finished | ticket 5 leaves two parts, the smaller tickets and the larger ones |
| The order they came in does not matter | the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -)) |
| Any key with an order | Treap&lt;Ticket>, ordered by number: 10 Ben, 11 Cat, 12 Ann |
| Good days and bad days | 1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at |

- **[The story, step by step](docs/treap-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. |
| `insert` | Insertion, with a number drawn at random. False if the key was there. Average O(log n), worst O(n). |
| `in_order` | Every key in order, by an in-order walk. While a node has a left side, that side's largest node is made to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n). |

The demo measures it, and prints:

```text
1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 tickets looked at
1,000 tickets that arrived in order: best 1, average 11.3, worst 20 tickets looked at
1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1000 tickets looked at
contains, insert and remove: best O(1) for the ticket at the top, average O(log n), worst O(n)
space: O(n), two pointers and one drawn number for each ticket
```

## The operations in code

### `contains`

```cpp
/** Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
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

From [treap.hpp](src/treap.hpp).

### `insert`

```cpp
/** Insertion, with a number drawn at random. False if the key was there. Average O(log n), worst O(n). */
bool insert(const K &key) {
    random ^= random << 13;                 /* xorshift: a small generator of random-looking numbers */
    random ^= random >> 17;
    random ^= random << 5;
    return insert(key, static_cast<int>(random & 0x7fffffff));
}
```

From [treap.hpp](src/treap.hpp).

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

From [treap.hpp](src/treap.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
~Treap() {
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
/** Insertion, with a number that the caller has drawn. */
bool insert(const K &key, int draw) {
    if (contains(key)) {
        return false;
    }
    Node **place = &top;
    while (*place != nullptr && (*place)->draw >= draw) {       /* these stay above the new node */
        place = key < (*place)->key ? &(*place)->left : &(*place)->right;
    }
    Node *fresh = new Node{key, draw};
    split(*place, key, fresh->left, fresh->right);
    *place = fresh;
    count++;
    return true;
}
```

```cpp
/** Removal: the two sides of the node are merged, and take its place. False if the key was not there. */
bool remove(const K &key) {
    Node **place = find(&top, key);
    Node *gone = *place;
    if (gone == nullptr) {
        return false;
    }
    merge(place, gone->left, gone->right);
    delete gone;
    count--;
    return true;
}
```

```cpp
/** The address of the pointer to the key's node, or of an empty pointer when it is not there. */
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
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [treap.hpp](src/treap.hpp) | A treap: a search tree from left to right, and a heap from top to bottom. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_treap.cpp](tests/test_treap.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-treap-v1](../06-treap-v1) | with loops, for one type of element |
| [06-treap-v2](../06-treap-v2) | recursively, for one type of element |
| **06-treap-v3** | with loops, for any type of element (this project) |
| [06-treap-v4](../06-treap-v4) | recursively, for any type of element |

---

Trees. Before this: [Splay Tree](../../trees/05-splay-tree-v1) · Next: [B-Tree](../../trees/07-b-tree-v1) · [All projects](../../index.md)
