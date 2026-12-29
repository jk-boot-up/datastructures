# Bloom Filter in C++

**A row of bits that remembers what it has seen, without storing any of it.**

![Bloom Filter](docs/images/structure.svg)

A row of bits that remembers which elements it has seen, without storing a single one of them.

Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may also have been turned on by others.

The element type needs a function hash_of(element).

## The example

Has this web address already been visited by the crawler?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Been there already? | a crawler reads a web page, finds links to others there, reads those, and so on |
| A row of bits | so take only a row of bits, all of them off:  00000000 00000000 00000000 |
| The answer is no | dogs.org has the places 1, 15 and 16, and the first one is off |
| The answer is yes, probably | cake.org: all three are on, so the crawler has been there: probably |
| Nothing can be taken out | to forget book.org, its bits would have to go off, but cake.org needs one of them too |
| How many bits | remember 1,000 addresses, and then ask for 10,000 others: |
| Any element with a hash | BloomFilter&lt;Page>: page 1 of cats.org? probably |
| Good days and bad days | 1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit |

- **[The story, step by step](docs/bloom-filter-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Turns the bits of an element on. O(k) for k places. |
| `might_contain` | False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. |

The demo measures it, and prints:

```text
1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit
1,000 new ones: best 1, average 2.0, worst 7 looks at a bit
add: always O(k) for k places; might_contain: best O(1), average and worst O(k)
space: O(m) for m bits, and none for the elements
```

## The operations in code

### `add`

```cpp
/** Turns the bits of an element on. O(k) for k places. */
void add(const V &element) {
    for (int i = 0; i < count_of_hashes; i++) {
        int bit = place(element, i);
        words[static_cast<size_t>(bit) / 64] |= std::uint64_t{1} << bit % 64;
    }
}
```

From [bloom_filter.hpp](src/bloom_filter.hpp).

### `might_contain`

```cpp
/** False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. */
bool might_contain(const V &element) const {
    for (int i = 0; i < count_of_hashes; i++) {
        if (!is_on(place(element, i))) {
            return false;
        }
    }
    return true;
}
```

From [bloom_filter.hpp](src/bloom_filter.hpp).

### The functions they use

```cpp
/** So many bits, and so many places for each element. */
BloomFilter(int size, int hashes) : count_of_bits(size), count_of_hashes(hashes) {
    if (size < 1 || hashes < 1) {
        throw std::invalid_argument("a filter needs bits and places");
    }
    words.resize((static_cast<size_t>(size) + 63) / 64);
}
```

```cpp
/** One of the places of an element. The hash is mixed well, and in another way for each number, so it looks like chance. */
int place(const V &element, int number) const {
    std::uint32_t h = hash_of(element) + static_cast<std::uint32_t>(number) * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return static_cast<int>((h ^ h >> 16) % static_cast<std::uint32_t>(count_of_bits));
}
```

```cpp
/** The hash function for strings. */
#ifndef HASH_HPP
#define HASH_HPP

#include <string>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. */
inline unsigned hash_of(const std::string &element) {
    unsigned hash = 0;
    for (char letter : element) {
        hash = 31 * hash + static_cast<unsigned char>(letter);
    }
    return hash;
}
```

```cpp
/** Start at 0, then for each letter multiply by 31 and add the letter's code. */
inline unsigned hash_of(const std::string &element) {
    unsigned hash = 0;
    for (char letter : element) {
        hash = 31 * hash + static_cast<unsigned char>(letter);
    }
    return hash;
}
```

## The files

| File | What is in it |
| --- | --- |
| [bloom_filter.hpp](src/bloom_filter.hpp) | A row of bits that remembers which elements it has seen, without storing a single one of them. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. |
| [hash.hpp](src/hash.hpp) | The hash function for strings. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_bloom_filter.cpp](tests/test_bloom_filter.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-bloom-filter-v1](../01-bloom-filter-v1) | with loops, for one type of element |
| **01-bloom-filter-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Inverted Index](../../strings/04-inverted-index) · Next: [Count-Min Sketch](../../probabilistic/02-count-min-sketch-v1) · [All projects](../../index.md)
