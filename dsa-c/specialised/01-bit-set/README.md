# Bit Set in C

**One bit for each seat in a cinema, and 64 seats in a single step.**

![Bit Set](docs/images/structure.svg)

A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set.

The bits are packed into numbers of 64 bits. So one step of the computer can work on 64 of them at once.

## The example

Which seats in a cinema row are booked. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A row in a cinema | a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat |
| Booking a seat | 0001000000000000  seat 3 is booked: turn bit 3 on |
| Two seats side by side | the first free seat is 1, but Ann and Ben want to sit together |
| The same seat twice | Cat comes in the afternoon and in the evening, and wants the same seat |
| How many are booked? | turn off the last bit that is on, again and again, until none is left: 6 times, so 6 seats |
| Good days and bad days | a million seats take 125,000 bytes, and with one byte for each it would be a million |

- **[The story, step by step](docs/bit-set-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. |
| `add` | Turns the bit on. O(1). |
| `take_out` | Turns the bit off. O(1). |
| `count` | How many bits are on. O(n / 64 + k) for k bits that are on. |
| `next_free` | The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. |
| `first_free_pair` | The first number that is not in the set, and neither is the next one. O(n / 64) at worst. |
| `add_all` | Adds all numbers of another set of the same size. O(n / 64). |
| `keep_common` | Keeps only the numbers that are in both sets. O(n / 64). |

The demo measures it, and prints:

```text
only each 10,000th seat is free; the next free one is found after: best 16, average 86.8, worst 157 looks
contains, add and take_out: always O(1)
next_free: best O(1), worst O(n / 64); add_all and keep_common: always O(n / 64)
space: O(n), one bit for each number that could be in the set, whether it is or not
```

## The operations in code

### `contains`

```c
/** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
int contains(const BitSet *set, int number) {
    return is_inside(set, number) && (set->words[number / 64] >> number % 64 & 1);
}
```

From [bit_set.c](src/bit_set.c).

### `add`

```c
/** Turns the bit on. O(1). */
Status add(BitSet *set, int number) {
    if (!is_inside(set, number)) {
        return STATUS_NO_SUCH_NUMBER;
    }
    set->words[number / 64] |= (uint64_t) 1 << number % 64;
    return STATUS_OK;
}
```

From [bit_set.c](src/bit_set.c).

### `take_out`

```c
/** Turns the bit off. O(1). */
Status take_out(BitSet *set, int number) {
    if (!is_inside(set, number)) {
        return STATUS_NO_SUCH_NUMBER;
    }
    set->words[number / 64] &= ~((uint64_t) 1 << number % 64);
    return STATUS_OK;
}
```

From [bit_set.c](src/bit_set.c).

### `count`

```c
/** How many bits are on. O(n / 64 + k) for k bits that are on. */
int count(const BitSet *set) {
    int count = 0;
    for (int w = 0; w < set->word_count; w++) {
        for (uint64_t word = set->words[w]; word != 0; word &= word - 1) {      /* turns the last bit that is on off */
            count++;
        }
    }
    return count;
}
```

From [bit_set.c](src/bit_set.c).

### `next_free`

```c
/** The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. */
int next_free(const BitSet *set, int from) {
    for (int w = from / 64; w < set->word_count; w++) {
        uint64_t free = free_bits(set, w);
        if (w == from / 64) {
            free &= ~(uint64_t) 0 << from % 64;         /* leave out what comes before */
        }
        if (free != 0) {
            return 64 * w + lowest(free);
        }
    }
    return -1;
}
```

From [bit_set.c](src/bit_set.c).

### `first_free_pair`

```c
/** The first number that is not in the set, and neither is the next one. O(n / 64) at worst. */
int first_free_pair(const BitSet *set) {
    for (int w = 0; w < set->word_count; w++) {
        uint64_t free = free_bits(set, w), next = free >> 1;            /* everybody looks at the neighbour */
        if (w + 1 < set->word_count) {
            next |= free_bits(set, w + 1) << 63;
        }
        if ((free & next) != 0) {
            return 64 * w + lowest(free & next);
        }
    }
    return -1;
}
```

From [bit_set.c](src/bit_set.c).

### The functions they use

```c
/** Working with the bits of a set. */
#include "bit_set.h"

#include <stdlib.h>

Status create(BitSet *set, int size) {
    set->words = NULL;
    set->size = set->word_count = 0;
    if (size < 0) {
        return STATUS_BAD_SIZE;
    }
    int word_count = size / 64 + (size % 64 > 0);
    set->words = calloc((size_t) word_count + 1, sizeof *set->words);
    if (set->words == NULL) {
        return STATUS_NO_MEMORY;
    }
    set->size = size;
    set->word_count = word_count;
    return STATUS_OK;
}
```

```c
/** The bits of a word turned around, and off behind the end of the set. */
static uint64_t free_bits(const BitSet *set, int w) {
    uint64_t free = ~set->words[w];
    return w == set->size / 64 ? free & (((uint64_t) 1 << set->size % 64) - 1) : free;
}
```

## The files

| File | What is in it |
| --- | --- |
| [bit_set.c](src/bit_set.c) | Working with the bits of a set. |
| [bit_set.h](src/bit_set.h) | A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the ticket office of a cinema. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_bit_set.c](tests/test_bit_set.c) | The tests: every behaviour of the structure, and its edge cases |

---

Specialised. Before this: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · Next: [Sparse Matrix](../../specialised/02-sparse-matrix) · [All projects](../../index.md)
