# Hash Table with Separate Chaining in C++

**A library where a small sum with the letters of the title names the shelf, so nobody has to search.**

![Hash Table with Separate Chaining](docs/images/structure.svg)

A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.

The hash function turns a key into a number, and the remainder after dividing by the number of buckets gives the bucket. Keys that land in the same bucket share a chain, searched one node at a time. With more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on average. If every key landed in one bucket it would be one long list: O(n).

Chains are walked recursively: look at one node, then call the same function for the rest.

The key type needs == and a function hash_of(key), and equal keys must have equal hashes.

## The example

A library's shelves, one shelf per first letter. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Looking along every shelf | 1,000 books in the order they arrived: finding one takes 500.5 comparisons on average |
| A sum that names the shelf | "Emma": E is 69, m is 109, m is 109, a is 97 |
| Two books, one shelf | Ivanhoe gives shelf 4 too, so the two make a chain: |
| More shelves | a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves |
| Changed and taken away | put(Emma, Jane Austen) replaces the old value, and there are still 7 books |
| Any key with a hash | ChainedHashTable&lt;Edition, std::string>: where is the 1815 Emma? basement |
| Good days and bad days | get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-table-separate-chaining-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). |
| `put` | Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). |
| `remove` | Deletion. True if the key was there. Average O(1), worst O(n). |
| `grow` | Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). |

The demo measures it, and prints:

```text
get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons
get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
get, put and remove: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely
space: O(n), with 2048 shelves for 1,000 books
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```cpp
/** Search: the address of the value for key, or nullptr. Best and average O(1), worst O(n). */
const V *get(const K &key) const {
    const Node *node = find(buckets[bucket_of(key)], key);
    return node == nullptr ? nullptr : &node->value;
}
```

From [chained_hash_table.hpp](src/chained_hash_table.hpp).

### `put`

```cpp
/** Insertion, or replacement when the key is there. True for a new key. Average O(1), worst O(n). */
bool put(const K &key, const V &value) {
    Node *node = find(buckets[bucket_of(key)], key);
    if (node != nullptr) {
        node->value = value;
        return false;
    }
    if (4 * (count + 1) > 3 * count_of_buckets) {
        grow();
    }
    int b = bucket_of(key);
    buckets[b] = new Node{key, value, buckets[b]};      /* the new node goes first in its chain */
    count++;
    return true;
}
```

From [chained_hash_table.hpp](src/chained_hash_table.hpp).

### `remove`

```cpp
/** Deletion. True if the key was there. Average O(1), worst O(n). */
bool remove(const K &key) {
    if (!remove_from(&buckets[bucket_of(key)], key)) {
        return false;
    }
    count--;
    return true;
}
```

From [chained_hash_table.hpp](src/chained_hash_table.hpp).

### `grow`

```cpp
/** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
void grow() {
    Node **old = buckets;
    int old_count = count_of_buckets;
    count_of_buckets = 2 * old_count;
    buckets = new Node *[count_of_buckets]();
    for (int b = 0; b < old_count; b++) {
        move_chain(old[b]);
    }
    delete[] old;
}
```

From [chained_hash_table.hpp](src/chained_hash_table.hpp).

### The functions they use

```cpp
/** link is the address of whatever points at the rest of the chain. */
static bool remove_from(Node **link, const K &key) {
    if (*link == nullptr) {
        return false;
    }
    if ((*link)->key == key) {
        Node *gone = *link;
        *link = gone->next;                 /* whatever pointed at the node now points past it */
        delete gone;
        return true;
    }
    return remove_from(&(*link)->next, key);
}
```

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
| [chained_hash_table.hpp](src/chained_hash_table.hpp) | A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a small library that works out a book's shelf from its title instead of searching for it. |
| [hash.hpp](src/hash.hpp) | The hash functions: one for each type of key. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_chained_hash_table.cpp](tests/test_chained_hash_table.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-hash-table-separate-chaining-v1](../01-hash-table-separate-chaining-v1) | with loops, for one type of element |
| [01-hash-table-separate-chaining-v2](../01-hash-table-separate-chaining-v2) | recursively, for one type of element |
| [01-hash-table-separate-chaining-v3](../01-hash-table-separate-chaining-v3) | with loops, for any type of element |
| **01-hash-table-separate-chaining-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [Deque](../../stacks-and-queues/04-deque-v1) · Next: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · [All projects](../../index.md)
