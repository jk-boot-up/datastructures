# Ternary Search Tree in C++

**A spell-checker's word list: each node has one letter and three ways on, so there are no empty places.**

![Ternary Search Tree](docs/images/structure.svg)

A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.

A trie node has room for all 26 letters, and most of that room is empty. Here a node has one letter and three ways on: left for a smaller letter in the same place, right for a larger one, and the middle for the next letter of the word. It works for any letters, and the words stay in order.

The left and right ways make small search trees, so they have the weakness of search trees: words that arrive in order make them long, and words in a mixed order keep them low.

Written recursively. A call goes one node further, so there are at most as many as the letters of the word, and the letters tried in each place.

## The example

A spell-checker's word list, using less memory. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A word list that must be small | a spell-checker needs a list of all words, and a trie finds any of them in a few steps |
| One letter, three ways on | here a node has one letter; when it fits, go on in the middle: t>h>e>n* |
| Is it a word? | contains(this) = true after comparing 6 letters: t, h, e, i, n, s |
| What could it have been? | someone could not read a letter: th?n fits than, then, thin |
| A word taken out | without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*) |
| Good days and bad days | 1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared |

- **[The story, step by step](docs/ternary-search-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a word. False if it was there. Average O(length + log n). |
| `contains` | Is this a whole word of the tree? Average O(length + log n). |

The demo measures it, and prints:

```text
1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared
1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared
contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)
best O(1), when the first letter is already missing
space: 4110 nodes, as many as a trie, but of 32 bytes each instead of 216
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```cpp
bool TernarySearchTree::insert(const std::string &word) {
    if (word.empty() || word.find(ANY) != std::string::npos) {
        throw std::invalid_argument("a word needs at least one letter, and no ?");
    }
    bool added = insert_rest(top, word, 0);
    count += added;
    return added;
}
```

From [ternary_search_tree.cpp](src/ternary_search_tree.cpp).

### `contains`

```cpp
bool TernarySearchTree::contains(const std::string &word) const {
    const Node *node = word.empty() ? nullptr : last(top, word);
    return node != nullptr && node->word;
}
```

From [ternary_search_tree.cpp](src/ternary_search_tree.cpp).

### The functions they use

```cpp
/** Recursive in every version: it goes no deeper than the longest search. */
static void destroy(Node *node) {
    if (node != nullptr) {
        destroy(node->left);
        destroy(node->middle);
        destroy(node->right);
        delete node;
    }
}
```

```cpp
/** Makes one search tree of two, where every letter of the first is smaller than every letter of the second. */
static Node *joined(Node *smaller, Node *larger) {
    if (smaller == nullptr || larger == nullptr) {
        return smaller == nullptr ? larger : smaller;
    }
    Node *smallest = larger;
    while (smallest->left != nullptr) {
        smallest = smallest->left;
    }
    smallest->left = smaller;
    return larger;
}
```

```cpp
/** Adds the letters of a word from place i on. True if the word is new. */
static bool insert_rest(Node *&place, const std::string &word, size_t i) {
    if (place == nullptr) {
        place = new Node{word[i]};
    }
    if (word[i] < place->letter) {
        return insert_rest(place->left, word, i);
    }
    if (word[i] > place->letter) {
        return insert_rest(place->right, word, i);
    }
    if (i + 1 < word.size()) {
        return insert_rest(place->middle, word, i + 1);
    }
    bool added = !place->word;                  /* base case: the last letter has its node */
    place->word = true;
    return added;
}
```

```cpp
/** The node of the last letter of a text that is not empty, or nullptr. */
static const Node *last(const Node *node, const std::string &text, size_t i = 0) {
    if (node == nullptr) {
        return nullptr;
    }
    if (text[i] != node->letter) {
        return last(text[i] < node->letter ? node->left : node->right, text, i);
    }
    return i + 1 == text.size() ? node : last(node->middle, text, i + 1);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a spell-checker: is it a word, and if not, what could it have been? |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [ternary_search_tree.cpp](src/ternary_search_tree.cpp) | The ternary search tree's operations, written recursively. |
| [ternary_search_tree.hpp](src/ternary_search_tree.hpp) | A ternary search tree: a trie in which the letters that can follow are kept in a small search tree. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_ternary_search_tree.cpp](tests/test_ternary_search_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [11-ternary-search-tree-v1](../11-ternary-search-tree-v1) | with loops, for one type of element |
| **11-ternary-search-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Radix Tree](../../trees/10-radix-tree-v1) · Next: [Segment Tree](../../trees/12-segment-tree-v1) · [All projects](../../index.md)
