# HyperLogLog in C

**Counts millions of different visitors with a few small numbers, like luck with a coin.**

![HyperLogLog](docs/images/structure.svg)

Tells about how many different elements there were, from one small number in each of a few drawers.

The hash of an element is like a row of coin tosses. Its first bits pick a drawer. Then the zeros before the first one are counted, and the drawer keeps the largest place of a first one that it has seen. Many zeros in a row are rare, so a large number tells that many different elements have come. An element that comes again changes nothing.

It works for any type of element: it only needs a function that makes a hash of one.

## The example

How many different people visited a website today?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| How many people were here? | a website wants to know how many different people came today, and many of them come again and again |
| Tossing a coin | somebody says: I have tossed a coin, and there were five zeros in a row before the first one |
| Sixteen drawers | one number alone could be luck, so take 16 drawers; the first four bits pick the drawer |
| Coming again | Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes |
| How many were there? | twelve more people come, Eve to Pam: |
| Monday and Tuesday | now with 1,024 drawers: 60,000 people on Monday, and it says 61341 |
| Any element with a hash | a counter for visitors: Ann from Rome, Ann from Oslo, and Ann from Rome again: 2 people |
| Good days and bad days | a million people come, and after each thousand of them, the number is wrong by so many of 1,000: |

- **[The story, step by step](docs/hyperloglog-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Notes an element. O(1). |
| `estimate` | O(m) for m drawers. |
| `merge` | Takes over all that another one has seen: the larger number of each pair of drawers. O(m). |

The demo measures it, and prints:

```text
wrong by: best 0, average 28.2, worst 105 of 1,000
add: always O(1), one drawer; estimate and merge: always O(m) for m drawers
space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people
```

## The operations in code

### `add`

```c
/** Notes an element. O(1). */
void add(HyperLogLog *counter, const void *element) {
    uint32_t hash = mixed_hash(counter, element), rest = hash << counter->bits;
    unsigned char *drawer = &counter->drawers[hash >> (32 - counter->bits)];
    int place = 1;                          /* the place of the first one behind the bits for the drawer */
    while (place <= 32 - counter->bits && rest >> 31 == 0) {
        rest <<= 1;
        place++;
    }
    if (place > *drawer) {
        *drawer = (unsigned char) place;
    }
}
```

From [hyperloglog.c](src/hyperloglog.c).

### `estimate`

```c
/** O(m) for m drawers. */
long estimate(const HyperLogLog *counter) {
    int m = counter->count, empty = 0;
    double sum = 0;
    for (int i = 0; i < m; i++) {
        sum += 1.0 / (double) ((uint64_t) 1 << counter->drawers[i]);
        empty += counter->drawers[i] == 0;
    }
    double alpha = m == 16 ? 0.673 : m == 32 ? 0.697 : m == 64 ? 0.709 : 0.7213 / (1 + 1.079 / m);
    double estimate = alpha * m * m / sum;
    if (estimate <= 2.5 * m && empty > 0) {
        estimate = 0;                       /* only few elements: the empty drawers tell more */
        for (int left = empty + 1; left <= m; left++) {
            estimate += (double) m / left;  /* to fill one more when so many are empty takes about m / left */
        }
    }
    return (long) (estimate + 0.5);
}
```

From [hyperloglog.c](src/hyperloglog.c).

### `merge`

```c
/** Takes over all that another one has seen: the larger number of each pair of drawers. O(m). */
Status merge(HyperLogLog *counter, const HyperLogLog *other) {
    if (other->bits != counter->bits) {
        return STATUS_BAD_SIZE;
    }
    for (int i = 0; i < counter->count; i++) {
        if (other->drawers[i] > counter->drawers[i]) {
            counter->drawers[i] = other->drawers[i];
        }
    }
    return STATUS_OK;
}
```

From [hyperloglog.c](src/hyperloglog.c).

### The functions they use

```c
/** Noting elements in the drawers, and telling how many there were. */
#include "hyperloglog.h"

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
/** The hash of an element, with all bits mixed well, so that each looks like the toss of a coin. */
uint32_t mixed_hash(const HyperLogLog *counter, const void *element) {
    uint32_t h = counter->hash(element);
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return h ^ h >> 16;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the owner of a website who wants to know how many different people have come. |
| [hyperloglog.c](src/hyperloglog.c) | Noting elements in the drawers, and telling how many there were. |
| [hyperloglog.h](src/hyperloglog.h) | Tells about how many different elements there were, from one small number in each of a few drawers. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hyperloglog.c](tests/test_hyperloglog.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-hyperloglog-v1](../03-hyperloglog-v1) | with loops, for one type of element |
| **03-hyperloglog-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Count-Min Sketch](../../probabilistic/02-count-min-sketch-v1) · Next: [Bit Set](../../specialised/01-bit-set) · [All projects](../../index.md)
