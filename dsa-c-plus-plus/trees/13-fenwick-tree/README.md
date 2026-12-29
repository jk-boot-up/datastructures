# Fenwick Tree in C++

**Steps counted by a watch: each entry covers only the last few days, so totals and changes are both quick.**

![Fenwick Tree](docs/images/structure.svg)

A Fenwick tree, also called a binary indexed tree: running totals that are quick to correct.

Entry i holds the sum of the last few days up to day i. How many days is the largest power of two that divides i: one day for every odd i, two for 2, 6 and 10, four for 4 and 12, eight for 8. A total is made of a few entries that lie end to end, and a day is covered by only a few entries.

It needs one number for each day, half of what a segment tree needs or less. But it can only answer questions where a part can be taken away again, as with sums. Days are counted from 1.

## The example

A running total of steps walked, updated every day. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| How far so far? | a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9 |
| Totals of a few days each | so let each entry cover only the last few days: 4 11 3 20 5 13 2 44 |
| The total up to a day | total(7) = 35, from 3 entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4 |
| A walk added late | two thousand more on day 3 changes 3 entries, 3, 4 and 8: 4 11 5 22 5 13 2 46 |
| When was the goal reached? | 30 thousand steps were reached on day 6: 27 after day 5, 35 after day 6 |
| Good days and bad days | a year of 365 days, asked and changed on each day |

- **[The story, step by step](docs/fenwick-tree-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Adds to one day, which may be less than nothing. O(log n). |
| `total` | The total of all days up to this one; 0 for day 0. O(log n). |
| `sum` | The sum from one day to another, both included. O(log n). |
| `day_of_reaching` | The first day on which the total is at least the goal, or size() + 1 if it never is. O(log n). No day may hold less than nothing. |

The demo measures it, and prints:

```text
running totals, one change: best 1, average 183.0, worst 365 numbers changed
this tree, one change: best 1, average 4.6, worst 9 entries changed
this tree, one total: best 1, average 4.1, worst 8 entries read, where running totals read 1
add and total: best O(1), average and worst O(log n)
space: O(n), one number for each day, and one more that is not used
```

## The operations in code

### `add`

```cpp
void FenwickTree::add(int day, long long amount) {
    check(day, 1);
    for (int i = day; i <= size(); i += covers(i)) {        /* on to the next entry that covers the day */
        entries[static_cast<size_t>(i)] += amount;
    }
}
```

From [fenwick_tree.cpp](src/fenwick_tree.cpp).

### `total`

```cpp
long long FenwickTree::total(int day) const {
    check(day, 0);
    long long total = 0;
    for (int i = day; i > 0; i -= covers(i)) {              /* back to the day before this entry begins */
        total += entries[static_cast<size_t>(i)];
    }
    return total;
}
```

From [fenwick_tree.cpp](src/fenwick_tree.cpp).

### `sum`

```cpp
long long FenwickTree::sum(int from, int to) const {
    check(from, 1);
    check(to, from);
    return total(to) - total(from - 1);
}
```

From [fenwick_tree.cpp](src/fenwick_tree.cpp).

### `day_of_reaching`

```cpp
int FenwickTree::day_of_reaching(long long goal) const {
    if (goal <= 0) {
        return 1;
    }
    int width = 1;
    while (width <= size() / 2) {
        width *= 2;
    }
    int day = 0;                                /* the goal is not yet reached on this day */
    for (; width > 0; width /= 2) {
        if (day + width <= size() && entries[static_cast<size_t>(day + width)] < goal) {
            day += width;
            goal -= entries[static_cast<size_t>(day)];
        }
    }
    return day + 1;
}
```

From [fenwick_tree.cpp](src/fenwick_tree.cpp).

### The functions they use

```cpp
/** The Fenwick tree's operations. */
#include "fenwick_tree.hpp"

#include <stdexcept>

FenwickTree::FenwickTree(int days) {
    if (days < 0) {
        throw std::invalid_argument("the number of days must not be negative");
    }
    entries.assign(static_cast<size_t>(days) + 1, 0);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a step counter: how far have I walked so far, when any day may still change? |
| [fenwick_tree.cpp](src/fenwick_tree.cpp) | The Fenwick tree's operations. |
| [fenwick_tree.hpp](src/fenwick_tree.hpp) | A Fenwick tree, also called a binary indexed tree: running totals that are quick to correct. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_fenwick_tree.cpp](tests/test_fenwick_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Trees. Before this: [Segment Tree](../../trees/12-segment-tree-v1) · Next: [Interval Tree](../../trees/14-interval-tree-v1) · [All projects](../../index.md)
