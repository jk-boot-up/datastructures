# Trie in C++

**A phone that suggests the rest of a word: words that begin alike share the same way down a tree of letters.**

![Trie](docs/images/structure.svg)

A trie: a tree of letters, in which a word is the way down from the top. The name comes from "retrieval", and is usually spoken like "try".

Words with the same beginning share the nodes of that beginning. So everything that starts with a few letters is in one place, and finding a word takes one step for each of its letters, however many other words there are. The price is memory: every node has room for all 26 letters.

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

- **[The story, step by step](docs/trie-v1-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `contains`

```cpp
bool Trie::contains(const std::string &word) const {
    const Node *node = follow(&top, word);
    return node != nullptr && node->word;
}
```

From [trie.cpp](src/trie.cpp).

### The functions they use

```cpp
/** The node at the end of some letters, or nullptr. */
static const Node *follow(const Node *node, const std::string &text) {
    for (size_t i = 0; i < text.size() && node != nullptr; i++) {
        node = is_letter(text[i]) ? node->below[text[i] - 'a'] : nullptr;
    }
    return node;
}
```

```cpp
bool Trie::insert(const std::string &word) {
    check(word);
    Node *node = &top;
    for (char c : word) {
        Node *&below = node->below[c - 'a'];
        if (below == nullptr) {
            below = new Node;
        }
        node = below;
    }
    if (node->word) {
        return false;
    }
    node->word = true;
    count++;
    return true;
}
```

```cpp
std::string Trie::suggest(const std::string &start, int most) const {
    const Node *node = follow(&top, start);
    std::string text = start, out;
    if (node == nullptr || most <= 0) {
        return out;
    }
    /* The way down is kept in path and in text. When a node has no more letters to offer, the walk goes back up
       by one, and carries on after the letter it came from. */
    std::vector<const Node *> path{node};
    int found = 0, letter = 0;
    if (node->word) {
        out = text;
        found++;
    }
    while (found < most) {
        while (letter < LETTERS && path.back()->below[letter] == nullptr) {
            letter++;
        }
        if (letter < LETTERS) {
            path.push_back(path.back()->below[letter]);
            text.push_back(static_cast<char>('a' + letter));
            if (path.back()->word) {
                out += (found++ > 0 ? ", " : "") + text;
            }
            letter = 0;
        } else if (path.size() == 1) {
            break;
        } else {
            letter = text.back() - 'a' + 1;
            text.pop_back();
            path.pop_back();
        }
    }
    return out;
}
```

```cpp
bool Trie::remove(const std::string &word) {
    if (!contains(word)) {
        return false;
    }
    Node *node = &top;
    Node **cut = nullptr;                       /* below the lowest node on the way that another word needs */
    for (char c : word) {
        Node **below = &node->below[c - 'a'];
        if (cut == nullptr || node->word || ways(node) > 1) {
            cut = below;
        }
        node = *below;
    }
    node->word = false;
    if (ways(node) == 0) {
        delete *cut;                            /* and all below it */
        *cut = nullptr;
    }
    count--;
    return true;
}
```

## The files

| File | What is in it |
| --- | --- |
| [demo.cpp](src/demo.cpp) | Follows a phone keyboard that suggests the rest of a word while it is typed. |
| [trie.cpp](src/trie.cpp) | The trie's operations, written with loops. |
| [trie.hpp](src/trie.hpp) | A trie: a tree of letters, in which a word is the way down from the top. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_trie.cpp](tests/test_trie.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **09-trie-v1** | with loops, for one type of element (this project) |
| [09-trie-v2](../09-trie-v2) | recursively, for one type of element |

---

Trees. Before this: [B+ Tree](../../trees/08-b-plus-tree-v1) · Next: [Radix Tree](../../trees/10-radix-tree-v1) · [All projects](../../index.md)
