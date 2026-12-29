# Consistent Hash Ring in C

**Books are shared among library branches on a circle, so when a branch opens, only its own share of books moves.**

![Consistent Hash Ring](docs/images/structure.svg)

A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys.

A hash gives every key a position on a circle, from 0 to 2^32 - 1. Each node has many points on the same circle. A key belongs to the first point at or after its position, going round from the end to the beginning. A new node only takes the keys just before its own points, and all the others stay where they were. The points are kept in a sorted array, so binary search finds the owner.

The binary search is written recursively: each call throws away half of the points.

The ring stores the addresses of the nodes, which the caller keeps. It does not store the keys.

## The example

Sharing out the library's books when a new branch opens. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One branch more, and every book moves | 1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch |
| Branches and books on one circle | West is at 105 degrees |
| Fair shares | with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal |
| The fourth branch opens | North 293, East 225, West 241, South 241 |
| A branch closes | North 391, West 314, South 295 |
| Any node, any key | whole numbers for both, from a customer to a machine: customer 5001 is on machine 2 |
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
| `add_node` | Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. |
| `remove_node` | Takes a node's points off the ring, in one pass. O(p). |
| `node_for` | The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. |

The demo measures it, and prints:

```text
finding a book's branch: best 8, average 8.3, worst 9 comparisons
that is O(log p) for p points, in the best, average and worst case alike
space: O(p); more points mean fairer shares and a bigger array
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `add_node`

```c
/** Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. */
Status add_node(HashRing *ring, const void *node) {
    int needed = ring->size + ring->points_per_node;
    if (needed > ring->capacity) {          /* all the room first, so a failure leaves the ring as it was */
        int capacity = needed > 2 * ring->capacity ? needed : 2 * ring->capacity;
        Point *bigger = realloc(ring->points, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            return STATUS_NO_MEMORY;
        }
        ring->points = bigger;
        ring->capacity = capacity;
    }
    uint32_t start = position_of(ring->hash_node(node));     /* scrambled first, so alike names do not share points */
    for (int i = 0; i < ring->points_per_node; i++) {
        uint32_t position = position_of(start + (uint32_t) i);
        int at = first_from(ring, position, 0, ring->size);
        for (int j = ring->size; j > at; j--) {
            ring->points[j] = ring->points[j - 1];
        }
        ring->points[at] = (Point) {position, node};
        ring->size++;
    }
    return STATUS_OK;
}
```

From [hash_ring.c](src/hash_ring.c).

### `remove_node`

```c
/** Takes a node's points off the ring, in one pass. O(p). */
Status remove_node(HashRing *ring, const void *node) {
    int kept = 0;
    for (int i = 0; i < ring->size; i++) {
        if (!ring->equal_nodes(ring->points[i].node, node)) {
            ring->points[kept++] = ring->points[i];
        }
    }
    Status status = kept < ring->size ? STATUS_OK : STATUS_NOT_FOUND;
    ring->size = kept;
    return status;
}
```

From [hash_ring.c](src/hash_ring.c).

### `node_for`

```c
/** The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. */
Status node_for(const HashRing *ring, const void *key, const void **node) {
    if (ring->size == 0) {
        return STATUS_NO_NODES;
    }
    int at = first_from(ring, position_of(ring->hash_key(key)), 0, ring->size);
    *node = ring->points[at == ring->size ? 0 : at].node;       /* past the last point, the ring starts again */
    return STATUS_OK;
}
```

From [hash_ring.c](src/hash_ring.c).

### The functions they use

```c
/** The ring's operations: a sorted array of points, and a recursive binary search. */
#include "hash_ring.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
uint32_t hash_string(const void *s) {
    uint32_t h = 0;
    for (const char *c = s; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

```c
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
uint32_t hash_string(const void *s) {
    uint32_t h = 0;
    for (const char *c = s; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

```c
/** Binary search between low and high: the index of the first point at or after a position, or high. */
static int first_from(const HashRing *ring, uint32_t position, int low, int high) {
    if (low == high) {                      /* base case: nothing left between them */
        return low;
    }
    int mid = low + (high - low) / 2;
    if (ring->points[mid].position < position) {
        return first_from(ring, position, mid + 1, high);
    }
    return first_from(ring, position, low, mid);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a library that shares its books among its branches, on the day a new branch opens. |
| [hash_ring.c](src/hash_ring.c) | The ring's operations: a sorted array of points, and a recursive binary search. |
| [hash_ring.h](src/hash_ring.h) | A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_ring.c](tests/test_hash_ring.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-consistent-hash-ring-v1](../06-consistent-hash-ring-v1) | with loops, for one type of element |
| [06-consistent-hash-ring-v2](../06-consistent-hash-ring-v2) | recursively, for one type of element |
| [06-consistent-hash-ring-v3](../06-consistent-hash-ring-v3) | with loops, for any type of element |
| **06-consistent-hash-ring-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [LRU Cache](../../hashing/05-lru-cache-v1) · Next: [Binary Tree](../../trees/01-binary-tree-v1) · [All projects](../../index.md)
