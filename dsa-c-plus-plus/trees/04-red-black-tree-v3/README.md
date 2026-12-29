# Red-Black Tree in C++

**A dictionary typed in from A to Z: two colours and two rules keep the tree from becoming a long line.**

![Red-Black Tree](docs/images/structure.svg)

A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.

Two rules hold at all times. A red node never has a red node directly below it. And every way down from the root to an empty place passes the same number of black nodes. The shortest way possible is all black, and the longest has a red node after every black one, so no way is more than twice as long as another, and the tree never has more than 2 x log2(n + 1) rows.

Insertion adds a red node, which can only break the first rule. Removing a black node breaks the second. Both are put right on the way back up, by changing colours and by turning a part. Written with loops, the path down must be remembered, so that it can be followed back up.

The key type needs only <. Two keys are equal when neither is smaller.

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
| Any key with an order | RedBlackTree&lt;Entry>, ordered by the word: elm = another tree, ivy = a climber, oak = a tree |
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
| `contains` | Is the key in the tree? Best O(1), average and worst O(log n). |
| `insert` | Insertion: a red node where the search ends, then the path is put right. False if the key was there. O(log n). |
| `remove` | Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then the path is put right if a black node was lost. False if the key was not there. O(log n). |
| `in_order` | Every key in order, by an in-order walk. O(n). |
| `separate_reds` | Puts a black node right when there are two reds in a row below it. O(1). |
| `restore_black` | One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1). True if the whole part now has a black too few. |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 words looked at
1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 words looked at
the price: at most two turns for each new word and three for each one taken out, each O(1)
contains, insert and remove: O(log n) on average and at worst; best O(1), when the first word is the one sought
space: O(n), two pointers and one colour for each word
```

## The operations in code

### `contains`

```cpp
/** Is the key in the tree? Best O(1), average and worst O(log n). */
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

From [red_black_tree.hpp](src/red_black_tree.hpp).

### `insert`

```cpp
/** Insertion: a red node where the search ends, then the path is put right. False if the key was there. O(log n). */
bool insert(const K &key) {
    Path path;
    Node **place = find(&top, key, path);
    if (*place != nullptr) {
        return false;
    }
    *place = new Node{key};
    count++;
    while (path.length > 0) {
        separate_reds(*path.places[--path.length]);
    }
    top->red = false;                       /* one more black node on every way down, so the rules hold */
    return true;
}
```

From [red_black_tree.hpp](src/red_black_tree.hpp).

### `remove`

```cpp
/**
 * Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then the path
 * is put right if a black node was lost. False if the key was not there. O(log n).
 */
bool remove(const K &key) {
    Path path;
    Node **place = find(&top, key, path);
    Node *node = *place;
    if (node == nullptr) {
        return false;
    }
    if (node->left != nullptr && node->right != nullptr) {
        path.add(place, false);
        place = &node->right;
        while ((*place)->left != nullptr) {
            path.add(place, true);
            place = &(*place)->left;
        }
        node->key = (*place)->key;
    }
    bool black_missing = take_out(*place);
    while (black_missing && path.length > 0) {
        path.length--;
        black_missing = restore_black(*path.places[path.length], path.went_left[path.length]);
    }
    if (top != nullptr) {
        top->red = false;
    }
    return true;
}
```

From [red_black_tree.hpp](src/red_black_tree.hpp).

### `in_order`

```cpp
/** Every key in order, by an in-order walk. O(n). */
void in_order(Visit visit, void *context) const {
    const Node *waiting[MOST_ROWS];
    int n = 0;
    const Node *node = top;
    while (node != nullptr || n > 0) {
        for (; node != nullptr; node = node->left) {
            waiting[n++] = node;
        }
        node = waiting[--n];
        visit(node->key, context);
        node = node->right;
    }
}
```

From [red_black_tree.hpp](src/red_black_tree.hpp).

### `separate_reds`

```cpp
/** Puts a black node right when there are two reds in a row below it. O(1). */
static void separate_reds(Node *&place) {
    Node *node = place;
    bool on_left = is_red(node->left) && has_red_below(node->left);
    bool on_right = is_red(node->right) && has_red_below(node->right);
    if (node->red || (!on_left && !on_right)) {
        return;
    }
    if (is_red(node->left) && is_red(node->right)) {
        node->left->red = false;            /* the black moves down one row, to both sides */
        node->right->red = false;
        node->red = true;
        return;
    }
    if (on_left && is_red(node->left->right)) {
        turn(node->left, true);             /* the second red is on the inside: turn it outside first */
    } else if (on_right && is_red(node->right->left)) {
        turn(node->right, false);
    }
    turn(place, on_right);
    place->red = false;
    node->red = true;
}
```

From [red_black_tree.hpp](src/red_black_tree.hpp).

### `restore_black`

```cpp
/**
 * One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1).
 * True if the whole part now has a black too few.
 */
static bool restore_black(Node *&place, bool on_left) {
    Node *node = place;
    Node *&other = on_left ? node->right : node->left;
    if (other->red) {                       /* turn the red one up, so that the other side is black */
        other->red = false;
        node->red = true;
        turn(place, on_left);
        return restore_black(on_left ? place->left : place->right, on_left);
    }
    if (!has_red_below(other)) {            /* take a black from the other side too */
        other->red = true;
        bool black_missing = !node->red;    /* a red top can turn black to make up for it */
        node->red = false;
        return black_missing;
    }
    if (!is_red(on_left ? other->right : other->left)) {
        turn(other, !on_left);              /* the red one is on the inside: turn it outside first */
    }
    turn(place, on_left);
    place->red = node->red;
    place->left->red = false;
    place->right->red = false;
    return false;
}
```

From [red_black_tree.hpp](src/red_black_tree.hpp).

### The functions they use

```cpp
/** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
static void turn(Node *&place, bool to_the_left) {
    Node *down = place;
    if (to_the_left) {
        place = down->right;
        down->right = place->left;
        place->left = down;
    } else {
        place = down->left;
        down->left = place->right;
        place->right = down;
    }
}
```

```cpp
/** Deletes a node that has at most one side, and puts that side in its place. True if a black node was lost. */
bool take_out(Node *&place) {
    Node *gone = place;
    place = gone->left != nullptr ? gone->left : gone->right;
    bool black_missing = !gone->red && place == nullptr;
    if (place != nullptr) {
        place->red = false;                 /* a single node on one side is always red: it becomes the lost black */
    }
    delete gone;
    count--;
    return black_missing;
}
```

```cpp
/** The address of the pointer to the key's node, or of the empty pointer where the key belongs. */
static Node **find(Node **place, const K &key, Path &path) {
    while (*place != nullptr) {
        bool left = key < (*place)->key;
        if (!left && !((*place)->key < key)) {
            break;
        }
        path.add(place, left);
        place = left ? &(*place)->left : &(*place)->right;
    }
    return place;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [red_black_tree.hpp](src/red_black_tree.hpp) | A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_red_black_tree.cpp](tests/test_red_black_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-red-black-tree-v1](../04-red-black-tree-v1) | with loops, for one type of element |
| [04-red-black-tree-v2](../04-red-black-tree-v2) | recursively, for one type of element |
| **04-red-black-tree-v3** | with loops, for any type of element (this project) |
| [04-red-black-tree-v4](../04-red-black-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [AVL Tree](../../trees/03-avl-tree-v1) · Next: [Splay Tree](../../trees/05-splay-tree-v1) · [All projects](../../index.md)
