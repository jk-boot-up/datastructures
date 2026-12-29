# Hash Set in C++

**A guest list that answers one question at once, is this name in, and never holds a name twice.**

![Hash Set](docs/images/structure.svg)

A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.

An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks along the chain first, which is why an element is never in the set twice. The buckets are doubled when there are more than 3 elements for every 4 of them, so the chains stay short.

Chains are walked recursively: look at one node, then call the same function for the rest.

The element type needs == and a function hash_of(element), and equal elements must have equal hashes.

## The example

The guest list at a party door: in or not. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A queue at the door | 1,000 names on paper, and each guest waits while the list is read: 500.5 names on average |
| Is this name in? | the family's list: {Dan, Ann, Ben, Cat} |
| Never in twice | add(Ann) = false, because Ann is in already, and there are still 4 names |
| Two lists, one party | family: {Ann, Ben, Eve, Cat} |
| Any element with a hash | HashSet&lt;Guest> holds 2 guests called Ann, from different streets |
| Good days and bad days | 1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-set-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the element in the set? Best and average O(1), worst O(n). |
| `add` | Puts the element in; false when it was in already, and nothing changed. Average O(1), worst O(n). |
| `remove` | Takes the element out; false when it was not in. Average O(1), worst O(n). |
| `add_all` | Union: adds everything that is in the other set. O(m) on average. |
| `add_common` | Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. |
| `grow` | Doubles the buckets and puts every node in the bucket it now belongs in. O(n). |

The demo measures it, and prints:

```text
1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons
1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons
1,024 names chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average
space: O(n), one node for each name
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```cpp
/** Is the element in the set? Best and average O(1), worst O(n). */
bool contains(const T &element) const {
    return contains(buckets[bucket_of(element)], element);
}
```

From [hash_set.hpp](src/hash_set.hpp).

### `add`

```cpp
/** Puts the element in; false when it was in already, and nothing changed. Average O(1), worst O(n). */
bool add(const T &element) {
    if (contains(element)) {
        return false;
    }
    if (4 * (count + 1) > 3 * count_of_buckets) {
        grow();
    }
    int b = bucket_of(element);
    buckets[b] = new Node{element, buckets[b]};
    count++;
    return true;
}
```

From [hash_set.hpp](src/hash_set.hpp).

### `remove`

```cpp
/** Takes the element out; false when it was not in. Average O(1), worst O(n). */
bool remove(const T &element) {
    if (!remove_from(&buckets[bucket_of(element)], element)) {
        return false;
    }
    count--;
    return true;
}
```

From [hash_set.hpp](src/hash_set.hpp).

### `add_all`

```cpp
/** Union: adds everything that is in the other set. O(m) on average. */
void add_all(const HashSet &other) {
    for (int b = 0; b < other.count_of_buckets; b++) {
        add_chain(other.buckets[b], nullptr);
    }
}
```

From [hash_set.hpp](src/hash_set.hpp).

### `add_common`

```cpp
/** Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. */
void add_common(const HashSet &a, const HashSet &b) {
    for (int bucket = 0; bucket < a.count_of_buckets; bucket++) {
        add_chain(a.buckets[bucket], &b);
    }
}
```

From [hash_set.hpp](src/hash_set.hpp).

### `grow`

```cpp
/** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
void grow() {
    Node **old = buckets;
    int old_count = count_of_buckets;
    count_of_buckets = 2 * old_count;
    buckets = new Node *[count_of_buckets]();
    for (int b = 0; b < old_count; b++) {
        for (Node *node = old[b]; node != nullptr;) {
            Node *next = node->next;
            int to = bucket_of(node->element);
            node->next = buckets[to];
            buckets[to] = node;
            node = next;
        }
    }
    delete[] old;
}
```

From [hash_set.hpp](src/hash_set.hpp).

### The functions they use

```cpp
/** The hash function for strings. */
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

```cpp
/** Adds the elements of a chain, or only those that are also in filter when there is one. */
void add_chain(const Node *node, const HashSet *filter) {
    if (node == nullptr) {
        return;
    }
    if (filter == nullptr || filter->contains(node->element)) {
        add(node->element);
    }
    add_chain(node->next, filter);
}
```

```cpp
/** link is the address of whatever points at the rest of the chain. */
static bool remove_from(Node **link, const T &element) {
    if (*link == nullptr) {
        return false;
    }
    if ((*link)->element == element) {
        Node *gone = *link;
        *link = gone->next;                 /* whatever pointed at the node now points past it */
        delete gone;
        return true;
    }
    return remove_from(&(*link)->next, element);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows the guest list at a party door: in or not, no name twice, and two lists made into one. |
| [hash.hpp](src/hash.hpp) | The hash function for strings. |
| [hash_set.hpp](src/hash_set.hpp) | A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_set.cpp](tests/test_hash_set.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-hash-set-v1](../04-hash-set-v1) | with loops, for one type of element |
| [04-hash-set-v2](../04-hash-set-v2) | recursively, for one type of element |
| [04-hash-set-v3](../04-hash-set-v3) | with loops, for any type of element |
| **04-hash-set-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · Next: [LRU Cache](../../hashing/05-lru-cache-v1) · [All projects](../../index.md)
