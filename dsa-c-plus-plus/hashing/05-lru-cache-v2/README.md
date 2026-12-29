# LRU Cache in C++

**A desk with room for three books: when a fourth is needed, the one unread for longest goes back to the library.**

![LRU Cache](docs/images/structure.svg)

A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.

Two structures share the same entries. A hash table finds an entry by its key in one step on average. A doubly linked list keeps the entries in order of use, so an entry that is used can be unlinked from the middle and put at the newest end, and the oldest dropped, each in one step. Neither alone would do: the table has no order, and the list has no quick way to find a key.

The key type needs == and a function hash_of(key), and equal keys must have equal hashes.

## The example

A small desk that keeps only the books you used most recently. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The library is far away | every book is in the library, but fetching one takes a long walk |
| Three books on the desk | read Emma: fetched from the library; newest to oldest: Emma |
| Reading one again | read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula |
| A fourth book | read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses |
| Two structures, one set of books | a hash table alone finds a book in one step, but cannot say which is the oldest |
| Any key, any value | LruCache&lt;int, Book> with room for two: adding number 103 drops 102, and get(102) finds nothing |
| Good days and bad days | 1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk |

- **[The story, step by step](docs/lru-cache-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | The address of the value for key, which becomes the newest entry; or nullptr, a miss. Average O(1), worst O(n). |
| `put` | Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n). |
| `unlink` | Takes an entry out of the line: its two neighbours are linked to each other. O(1). |

The demo measures it, and prints:

```text
finding one of 1,000: best 1, average 1.3, worst 2 comparisons
get and put: O(1) on average, O(n) if every key has the same hash
space: O(capacity), three pointers for each entry, however many books the library has
```

## The operations in code

### `get`

```cpp
/** The address of the value for key, which becomes the newest entry; or nullptr, a miss. Average O(1), worst O(n). */
const V *get(const K &key) {
    Entry *entry = find(key);
    if (entry == nullptr) {
        return nullptr;
    }
    unlink(entry);
    link_as_newest(entry);
    return &entry->value;
}
```

From [lru_cache.hpp](src/lru_cache.hpp).

### `put`

```cpp
/** Puts a value in as the newest entry. If the cache is full, the oldest entry goes. Average O(1), worst O(n). */
void put(const K &key, const V &value) {
    Entry *entry = find(key);
    if (entry != nullptr) {
        entry->value = value;
        unlink(entry);
    } else {
        if (count == room) {
            drop_oldest();
        }
        Entry *&bucket = buckets[bucket_of(key)];
        entry = new Entry{key, value, bucket};
        bucket = entry;
        count++;
    }
    link_as_newest(entry);
}
```

From [lru_cache.hpp](src/lru_cache.hpp).

### `unlink`

```cpp
/** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
void unlink(Entry *entry) {
    (entry->newer == nullptr ? first : entry->newer->older) = entry->older;
    (entry->older == nullptr ? last : entry->older->newer) = entry->newer;
}
```

From [lru_cache.hpp](src/lru_cache.hpp).

### The functions they use

```cpp
/** The hash functions: one for each type of key. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &key) {
    unsigned h = 0;
    for (char c : key) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

```cpp
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &key) {
    unsigned h = 0;
    for (char c : key) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a small desk that has room for three books, and what happens when a fourth is fetched. |
| [hash.hpp](src/hash.hpp) | The hash functions: one for each type of key. |
| [lru_cache.hpp](src/lru_cache.hpp) | A cache that holds a fixed number of entries and, when it is full, drops the least recently used one. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_lru_cache.cpp](tests/test_lru_cache.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-lru-cache-v1](../05-lru-cache-v1) | with loops, for one type of element |
| **05-lru-cache-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Set](../../hashing/04-hash-set-v1) · Next: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · [All projects](../../index.md)
