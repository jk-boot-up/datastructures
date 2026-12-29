# Consistent Hash Ring in C++

**Books are shared among library branches on a circle, so when a branch opens, only its own share of books moves.**

![Consistent Hash Ring](docs/images/structure.svg)

A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys.

A hash gives every key a position on a circle, from 0 to 2^32 - 1. Each node has many points on the same circle. A key belongs to the first point at or after its position, going round from the end to the beginning. A new node only takes the keys just before its own points, and all the others stay where they were. The points are kept in a sorted array, so binary search finds the owner.

The binary search is written recursively: each call throws away half of the points.

Nodes need ==, and nodes and keys need a function hash_of; equal ones must have equal hashes.

## The example

Sharing out the library's books when a new branch opens. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One branch more, and every book moves | 1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch |
| Branches and books on one circle | West is at 105 degrees |
| Fair shares | with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal |
| The fourth branch opens | North 293, East 225, West 241, South 241 |
| A branch closes | North 391, West 314, South 295 |
| Any node, any key | HashRing&lt;int, int>, from a customer's number to a machine: customer 5001 is on machine 2 |
| Good days and bad days | the ring has 300 points |

- **[The story, step by step](docs/consistent-hash-ring-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. |
| `remove` | Takes a node's points off the ring, in one pass. False when it had none. O(p). |
| `node_for` | The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. |

The demo measures it, and prints:

```text
finding a book's branch: best 8, average 8.3, worst 9 comparisons
that is O(log p) for p points, in the best, average and worst case alike
space: O(p); more points mean fairer shares and a bigger array
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add`

```cpp
/** Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. */
void add(const T &node) {
    unsigned start = position_of(hash_of(node));    /* scrambled first, so alike names do not share points */
    for (int i = 0; i < points_per_node; i++) {
        unsigned position = position_of(start + static_cast<unsigned>(i));
        int at = first_from(position, 0, count);
        if (count == capacity) {
            grow();
        }
        for (int j = count; j > at; j--) {
            points[j] = points[j - 1];
        }
        points[at] = Point{position, node};
        count++;
    }
}
```

From [hash_ring.hpp](src/hash_ring.hpp).

### `remove`

```cpp
/** Takes a node's points off the ring, in one pass. False when it had none. O(p). */
bool remove(const T &node) {
    int kept = 0;
    for (int i = 0; i < count; i++) {
        if (!(points[i].node == node)) {
            points[kept++] = points[i];
        }
    }
    bool removed = kept < count;
    count = kept;
    return removed;
}
```

From [hash_ring.hpp](src/hash_ring.hpp).

### `node_for`

```cpp
/** The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. */
const T &node_for(const K &key) const {
    if (count == 0) {
        throw std::logic_error("the ring has no nodes");
    }
    int at = first_from(position_of(hash_of(key)), 0, count);
    return points[at == count ? 0 : at].node;       /* past the last point, the ring starts again */
}
```

From [hash_ring.hpp](src/hash_ring.hpp).

### The functions they use

```cpp
/** The hash functions: one for each type of node or key. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &s) {
    unsigned h = 0;
    for (char c : s) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

```cpp
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
inline unsigned hash_of(const std::string &s) {
    unsigned h = 0;
    for (char c : s) {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}
```

```cpp
/** Where on the ring a hash lands, from 0 to 2^32 - 1. The mixing sends similar hashes far apart. */
inline unsigned position_of(unsigned h) {
    h ^= h >> 16;
    h *= 0x85ebca6bu;
    h ^= h >> 13;
    h *= 0xc2b2ae35u;
    h ^= h >> 16;
    return h;
}
```

```cpp
/** Binary search between low and high: the index of the first point at or after a position, or count. */
int first_from(unsigned position, int low, int high) const {
    if (low == high) {                              /* base case: nothing left between them */
        return low;
    }
    int mid = low + (high - low) / 2;
    return points[mid].position < position ? first_from(position, mid + 1, high) : first_from(position, low, mid);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a library that shares its books among its branches, on the day a new branch opens. |
| [hash.hpp](src/hash.hpp) | The hash functions: one for each type of node or key. |
| [hash_ring.hpp](src/hash_ring.hpp) | A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_ring.cpp](tests/test_hash_ring.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-consistent-hash-ring-v1](../06-consistent-hash-ring-v1) | with loops, for one type of element |
| [06-consistent-hash-ring-v2](../06-consistent-hash-ring-v2) | recursively, for one type of element |
| [06-consistent-hash-ring-v3](../06-consistent-hash-ring-v3) | with loops, for any type of element |
| **06-consistent-hash-ring-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [LRU Cache](../../hashing/05-lru-cache-v1) · Next: [Binary Tree](../../trees/01-binary-tree-v1) · [All projects](../../index.md)
