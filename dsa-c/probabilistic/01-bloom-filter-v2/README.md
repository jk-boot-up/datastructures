# Bloom Filter in C

**A row of bits that remembers what it has seen, without storing any of it.**

![Bloom Filter](docs/images/structure.svg)

A row of bits that remembers which elements it has seen, without storing a single one of them.

Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may also have been turned on by others.

The filter works for any type of element: it only needs a function that makes a hash of one.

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
| Any element with a hash | a filter for pages: page 1 of cats.org? probably |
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
| `might_contain` | Best O(1), when the first bit is off, and worst O(k) for k places. |

The demo measures it, and prints:

```text
1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit
1,000 new ones: best 1, average 2.0, worst 7 looks at a bit
add: always O(k) for k places; might_contain: best O(1), average and worst O(k)
space: O(m) for m bits, and none for the elements
```

## The operations in code

### `add`

```c
/** Turns the bits of an element on. O(k) for k places. */
void add(BloomFilter *filter, const void *element) {
    for (int i = 0; i < filter->hashes; i++) {
        int place = place_of(filter, element, i);
        filter->words[place / 64] |= (uint64_t) 1 << place % 64;
    }
}
```

From [bloom_filter.c](src/bloom_filter.c).

### `might_contain`

```c
/** Best O(1), when the first bit is off, and worst O(k) for k places. */
int might_contain(const BloomFilter *filter, const void *element) {
    for (int i = 0; i < filter->hashes; i++) {
        if (!is_on(filter, place_of(filter, element, i))) {
            return 0;
        }
    }
    return 1;
}
```

From [bloom_filter.c](src/bloom_filter.c).

### The functions they use

```c
/** The bits of a Bloom filter. */
#include "bloom_filter.h"

#include <stdlib.h>

unsigned hash_string(const void *element) {
    unsigned hash = 0;
    for (const char *letter = element; *letter != '\0'; letter++) {
        hash = 31 * hash + (unsigned char) *letter;
    }
    return hash;
}
```

```c
/** One of the places of an element. The hash is mixed well, and in another way for each number, so it looks like chance. */
int place_of(const BloomFilter *filter, const void *element, int number) {
    uint32_t h = filter->hash(element) + (uint32_t) number * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return (int) ((h ^ h >> 16) % (uint32_t) filter->size);
}
```

## The files

| File | What is in it |
| --- | --- |
| [bloom_filter.c](src/bloom_filter.c) | The bits of a Bloom filter. |
| [bloom_filter.h](src/bloom_filter.h) | A row of bits that remembers which elements it has seen, without storing a single one of them. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_bloom_filter.c](tests/test_bloom_filter.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-bloom-filter-v1](../01-bloom-filter-v1) | with loops, for one type of element |
| **01-bloom-filter-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Inverted Index](../../strings/04-inverted-index) · Next: [Count-Min Sketch](../../probabilistic/02-count-min-sketch-v1) · [All projects](../../index.md)
