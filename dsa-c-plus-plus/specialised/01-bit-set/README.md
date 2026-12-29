# Bit Set in C++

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
| `remove` | Turns the bit off. O(1). |
| `count` | How many bits are on. O(n / 64 + k) for k bits that are on. |
| `next_free` | The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. |
| `first_free_pair` | The first number that is not in the set, and neither is the next one. O(n / 64) at worst. |
| `add_all` | Adds all numbers of another set of the same size. O(n / 64). |
| `keep_common` | Keeps only the numbers that are in both sets. O(n / 64). |

The demo measures it, and prints:

```text
only each 10,000th seat is free; the next free one is found after: best 16, average 86.8, worst 157 looks
contains, add and remove: always O(1)
next_free: best O(1), worst O(n / 64); add_all and keep_common: always O(n / 64)
space: O(n), one bit for each number that could be in the set, whether it is or not
```

## The operations in code

### `contains`

```cpp
/** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
bool BitSet::contains(int number) const {
    check(number);
    return words[static_cast<size_t>(number) / 64] >> number % 64 & 1;
}
```

From [bit_set.cpp](src/bit_set.cpp).

### `add`

```cpp
/** Turns the bit on. O(1). */
void BitSet::add(int number) {
    check(number);
    words[static_cast<size_t>(number) / 64] |= std::uint64_t{1} << number % 64;
}
```

From [bit_set.cpp](src/bit_set.cpp).

### `remove`

```cpp
/** Turns the bit off. O(1). */
void BitSet::remove(int number) {
    check(number);
    words[static_cast<size_t>(number) / 64] &= ~(std::uint64_t{1} << number % 64);
}
```

From [bit_set.cpp](src/bit_set.cpp).

### `count`

```cpp
/** How many bits are on. O(n / 64 + k) for k bits that are on. */
int BitSet::count() const {
    int count = 0;
    for (std::uint64_t word : words) {
        for (; word != 0; word &= word - 1) {           /* turns the last bit that is on off */
            count++;
        }
    }
    return count;
}
```

From [bit_set.cpp](src/bit_set.cpp).

### `next_free`

```cpp
/** The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. */
int BitSet::next_free(int from) const {
    size_t first = static_cast<size_t>(from) / 64;
    for (size_t w = first; w < words.size(); w++) {
        std::uint64_t free = free_bits(w);
        if (w == first) {
            free &= ~std::uint64_t{0} << from % 64;     /* leave out what comes before */
        }
        if (free != 0) {
            return 64 * static_cast<int>(w) + lowest(free);
        }
    }
    return -1;
}
```

From [bit_set.cpp](src/bit_set.cpp).

### `first_free_pair`

```cpp
/** The first number that is not in the set, and neither is the next one. O(n / 64) at worst. */
int BitSet::first_free_pair() const {
    for (size_t w = 0; w < words.size(); w++) {
        std::uint64_t free = free_bits(w), next = free >> 1;            /* everybody looks at the neighbour */
        if (w + 1 < words.size()) {
            next |= free_bits(w + 1) << 63;
        }
        if ((free & next) != 0) {
            return 64 * static_cast<int>(w) + lowest(free & next);
        }
    }
    return -1;
}
```

From [bit_set.cpp](src/bit_set.cpp).

### The functions they use

```cpp
/** Working with the bits of a set. */
#include "bit_set.hpp"

#include <stdexcept>

BitSet::BitSet(int size) : count_of_numbers(size) {
    if (size < 0) {
        throw std::invalid_argument("a size cannot be negative");
    }
    words.resize((static_cast<size_t>(size) + 63) / 64);
}
```

```cpp
/** The bits of a word turned around, and off behind the end of the set. */
std::uint64_t BitSet::free_bits(size_t w) const {
    std::uint64_t free = ~words[w];
    bool last = w == static_cast<size_t>(count_of_numbers) / 64;
    return last ? free & ((std::uint64_t{1} << count_of_numbers % 64) - 1) : free;
}
```

## The files

| File | What is in it |
| --- | --- |
| [bit_set.cpp](src/bit_set.cpp) | Working with the bits of a set. |
| [bit_set.hpp](src/bit_set.hpp) | A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows the ticket office of a cinema. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_bit_set.cpp](tests/test_bit_set.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Specialised. Before this: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · Next: [Sparse Matrix](../../specialised/02-sparse-matrix) · [All projects](../../index.md)
