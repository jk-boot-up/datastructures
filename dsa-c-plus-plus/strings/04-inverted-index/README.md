# Inverted Index in C++

**For each word, the list of the pages it is on, like the index at the back of a book.**

![Inverted Index](docs/images/structure.svg)

An index as at the back of a book: for each word, the list of the pages it is on.

The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is sorted, and two lists can be walked side by side to find the pages with both words.

## The example

A book's index at the back, built by a program. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A cookbook without an index | page 1: Apple pie with cream |
| The index at the back | so go through the book once, and write down for each word on which pages it is |
| Looking up a word | apple is on the pages 1, 2, 5 |
| Two words at once | apples and cream: apple 1, 2, 5 and cream 1, 4, 5 |
| One more page | page 6 is about pear cake with cream, cream, and more cream |
| Good days and bad days | a book with 1,000 pages and 100,000 words, 1000 of them different |

- **[The story, step by step](docs/inverted-index-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add_page` | Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. |
| `find` | The entry of a word, or nullptr when it is nowhere in the book. Average O(1). |
| `pages_with_both` | Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. |
| `sorted` | A heap sort, as the words are printed at the back of the book. O(w log w) for w words. |

The demo measures it, and prints:

```text
each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000
pages with two words: best 137, average 169.9, worst 179 steps
find: best and average O(1), worst O(w) for w words, when all are in the same bucket
pages_with_both: O(a + b), for words on a and on b pages; add_page: O(1) on average for each word
space: O(p), one number for each word on each page
```

## The operations in code

### `add_page`

```cpp
/** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. */
int InvertedIndex::add_page(const std::string &text) {
    page_count++;
    std::string word;
    for (char letter : text + ' ') {
        int small = std::tolower(static_cast<unsigned char>(letter));
        if (small >= 'a' && small <= 'z') {
            word += static_cast<char>(small);
        } else if (!word.empty()) {
            add(word);
            word.clear();
        }
    }
    return page_count;
}
```

From [inverted_index.cpp](src/inverted_index.cpp).

### `find`

```cpp
/** The entry of a word, or nullptr when it is nowhere in the book. Average O(1). */
const InvertedIndex::Entry *InvertedIndex::find(const std::string &word) const {
    const Entry *e = buckets[bucket_of(word)];
    while (e != nullptr && e->word != word) {
        e = e->next;
    }
    return e;
}
```

From [inverted_index.cpp](src/inverted_index.cpp).

### `pages_with_both`

```cpp
/** Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. */
int InvertedIndex::pages_with_both(const std::string &word, const std::string &other, int *found) const {
    const Entry *a = find(word), *b = find(other);
    int n = 0;
    if (a == nullptr || b == nullptr) {
        return n;
    }
    for (int i = 0, k = 0; i < a->count && k < b->count; ) {
        int difference = a->pages[i] - b->pages[k];
        if (difference == 0) {
            found[n++] = a->pages[i];
        }
        i += difference <= 0;
        k += difference >= 0;
    }
    return n;
}
```

From [inverted_index.cpp](src/inverted_index.cpp).

### `sorted`

```cpp
/** A heap sort, as the words are printed at the back of the book. O(w log w) for w words. */
void InvertedIndex::sorted(const Entry **all) const {
    int n = 0;
    for (int b = 0; b < room; b++) {
        for (const Entry *e = buckets[b]; e != nullptr; e = e->next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {
        const Entry *e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
}
```

From [inverted_index.cpp](src/inverted_index.cpp).

### The functions they use

```cpp
/** Reading the pages of a book, and looking words up. */
#include "inverted_index.hpp"

#include <cctype>

InvertedIndex::~InvertedIndex() {
    for (int b = 0; b < room; b++) {
        while (buckets[b] != nullptr) {
            Entry *gone = buckets[b];
            buckets[b] = gone->next;
            delete[] gone->pages;
            delete gone;
        }
    }
    delete[] buckets;
}
```

```cpp
int InvertedIndex::pages_with_both(const std::string &word, const std::string &other, int *found) const {
    const Entry *a = find(word), *b = find(other);
    int n = 0;
    if (a == nullptr || b == nullptr) {
        return n;
    }
    for (int i = 0, k = 0; i < a->count && k < b->count; ) {
        int difference = a->pages[i] - b->pages[k];
        if (difference == 0) {
            found[n++] = a->pages[i];
        }
        i += difference <= 0;
        k += difference >= 0;
    }
    return n;
}
```

```cpp
void InvertedIndex::sorted(const Entry **all) const {
    int n = 0;
    for (int b = 0; b < room; b++) {
        for (const Entry *e = buckets[b]; e != nullptr; e = e->next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {
        const Entry *e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a program that makes the index at the back of a small cookbook. |
| [inverted_index.cpp](src/inverted_index.cpp) | Reading the pages of a book, and looking words up. |
| [inverted_index.hpp](src/inverted_index.hpp) | An index as at the back of a book: for each word, the list of the pages it is on. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_inverted_index.cpp](tests/test_inverted_index.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Suffix Array](../../strings/03-suffix-array) · Next: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · [All projects](../../index.md)
