# Radix Tree in C++

**Words on a phone, kept in whole pieces: letters stay together until there are two ways to go on.**

![Radix Tree](docs/images/structure.svg)

A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on.

In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut in two only when a new word leaves its piece in the middle, and two nodes become one again when the word that made them part is gone. So there are never twice as many nodes as words, however long the words are.

Written recursively: a word is a piece, and then the rest of the word below it. There are at most as many calls as the word has letters, so they cannot overflow the call stack.

## The example

The same suggestions, with shared beginnings stored once. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Lonely letters | a trie keeps a phone's words as a tree with one letter in each node |
| A whole piece in one node | so keep the letters together until something branches off: (interview*) |
| Is it a word? | contains(internet) = true, through 3 nodes: inter, n, et |
| What the phone suggests | i, n, t, e, r, v: interval, interview |
| A word taken out | without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*)) |
| Good days and bad days | among 1,000 words of six letters, finding one goes through 3 nodes instead of 6 |

- **[The story, step by step](docs/radix-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. False if it was there already. O(length of the word). |
| `contains` | Is this a whole word of the tree? O(length of the word). |

The demo measures it, and prints:

```text
contains, insert and remove: O(length of the word), since all its letters are still compared
best O(1), when no word starts with its first letter
space: 1111 nodes, where a trie needs 4111
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```cpp
bool RadixTree::insert(const std::string &word) {
    if (word.empty()) {
        throw std::invalid_argument("a word needs at least one letter");
    }
    bool added = insert_rest(top, word, 0);
    count += added;
    return added;
}
```

From [radix_tree.cpp](src/radix_tree.cpp).

### `contains`

```cpp
bool RadixTree::contains(const std::string &word) const {
    return contains_rest(top, word, 0);
}
```

From [radix_tree.cpp](src/radix_tree.cpp).

### The functions they use

```cpp
/** Deletes everything below a node. Recursive in every version: it goes no deeper than the longest word. */
static void destroy_below(Node &node) {
    while (node.below != nullptr) {
        Node *gone = node.below;
        node.below = gone->next;
        destroy_below(*gone);
        delete gone;
    }
}
```

```cpp
/** The pointer to the node below whose piece begins with a letter, or the place where such a node belongs. */
static Node **place_for(Node &node, char letter) {
    Node **place = &node.below;
    while (*place != nullptr && (*place)->piece[0] < letter) {
        place = &(*place)->next;
    }
    return place;
}
```

```cpp
/** Cuts a node's piece in two: the letters from place at on move to a new node below. */
static void split(Node &node, size_t at) {
    node.below = new Node{node.piece.substr(at), node.word, node.below, nullptr};
    node.piece.resize(at);
    node.word = false;
}
```

```cpp
/** The node one piece further along a word, which is made, or cut to fit, if need be. */
static Node &step(Node &node, const std::string &word, size_t i) {
    Node **place = place_for(node, word[i]);
    if (*place == nullptr || (*place)->piece[0] != word[i]) {
        *place = new Node{word.substr(i), false, nullptr, *place};      /* the rest is one new piece */
    }
    Node &below = **place;
    size_t shared = 1;
    while (shared < below.piece.size() && i + shared < word.size() && below.piece[shared] == word[i + shared]) {
        shared++;
    }
    if (shared < below.piece.size()) {
        split(below, shared);
    }
    return below;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.cpp](src/demo.cpp) | Follows the phone keyboard again, when its words are long and share long beginnings. |
| [radix_tree.cpp](src/radix_tree.cpp) | The radix tree's operations, written recursively. |
| [radix_tree.hpp](src/radix_tree.hpp) | A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one way to go on. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_radix_tree.cpp](tests/test_radix_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [10-radix-tree-v1](../10-radix-tree-v1) | with loops, for one type of element |
| **10-radix-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Trie](../../trees/09-trie-v1) · Next: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · [All projects](../../index.md)
