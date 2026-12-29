# Trie in C++

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

Written recursively: a word is its first letter, and then the rest of the word in the node below. The calls go as deep as the word is long, so they cannot overflow the call stack.

## The example

A phone keyboard suggesting the rest of a word. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The rest of a word | you type c, a, r, and the phone already offers card, care and cart |
| A tree of letters | car is three steps down, with a star where a word ends: (c(a(r*))) |
| Is it a word? | contains(care) = true after 4 letters |
| What the phone suggests | c, a, r: car, card, care, cart |
| A word taken out | without card its d goes: (c(a(r*(e* t*) t*)) d(o*(g*))) |
| Good days and bad days | among 1,000 words, finding one of six letters takes 6 steps, and among a million it would too |

- **[The story, step by step](docs/trie-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. |

The demo measures it, and prints:

```text
contains, insert and remove: O(length of the word); best O(1), when nothing starts with its first letter
suggestions: O(letters typed), and then the part of the trie that is shown
space: those 1,000 words need 4111 nodes of 216 bytes, and nearly all their places are empty
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```cpp
bool Trie::contains(const std::string &word) const {
    const Node *node = follow(&top, word, 0);
    return node != nullptr && node->word;
}
```

From [trie.cpp](src/trie.cpp).

### The functions they use

```cpp
/** The node at the end of some letters, or nullptr. The letters before place i have been followed already. */
static const Node *follow(const Node *node, const std::string &text, size_t i) {
    if (node == nullptr || i == text.size()) {  /* base case: all letters are used up, or no word goes on */
        return node;
    }
    return is_letter(text[i]) ? follow(node->below[text[i] - 'a'], text, i + 1) : nullptr;
}
```

```cpp
/** Adds the rest of a word below a node. True if it is new. */
static bool insert_rest(Node *node, const std::string &word, size_t i) {
    if (i == word.size()) {
        bool added = !node->word;
        node->word = true;
        return added;
    }
    Node *&below = node->below[word[i] - 'a'];
    if (below == nullptr) {
        below = new Node;
    }
    return insert_rest(below, word, i + 1);
}
```

```cpp
/** Adds the words from a node on to out. text holds the letters on the way to the node. */
static void suggest_from(const Node *node, std::string &text, int &most, std::string &out) {
    if (node->word && most > 0) {
        out += (out.empty() ? "" : ", ") + text;
        most--;
    }
    for (int i = 0; i < Trie::LETTERS && most > 0; i++) {
        if (node->below[i] != nullptr) {
            text.push_back(static_cast<char>('a' + i));
            suggest_from(node->below[i], text, most, out);
            text.pop_back();
        }
    }
}
```

```cpp
/** Takes the rest of a word out below a node. True if no word needs the node any more. */
static bool remove_rest(Node *node, const std::string &word, size_t i) {
    if (i == word.size()) {
        node->word = false;
    } else {
        Node *&below = node->below[word[i] - 'a'];
        if (remove_rest(below, word, i + 1)) {
            delete below;
            below = nullptr;
        }
    }
    return !node->word && ways(node) == 0;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.cpp](src/demo.cpp) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [trie.cpp](src/trie.cpp) | The trie's operations, written recursively. |
| [trie.hpp](src/trie.hpp) | A trie: a tree of letters, in which a word is the way down from the top. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_trie.cpp](tests/test_trie.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [09-trie-v1](../09-trie-v1) | with loops, for one type of element |
| **09-trie-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
