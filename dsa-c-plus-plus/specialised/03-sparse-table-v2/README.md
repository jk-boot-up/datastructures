# Sparse Table in C++

**The coldest day in any range of a year, always after two looks.**

![Sparse Table](docs/images/structure.svg)

The coldest day in any range of days, always after two looks.

The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still the coldest one. The temperatures must not change after that.

## The example

The coldest day in any range of a year's temperatures. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The coldest day from here to there | eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3 |
| Work out some answers before | the lowest temperature of each 1, 2, 4 and 8 days in a row: |
| Two answers are enough | day 1 to day 6 are six days, and there is no row for six, but there is one for four |
| A whole year | the coldest of the 91 days from day 90 to day 180: day 93 with 5 degrees, after 2 looks |
| Good days and bad days | 1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks |

- **[The story, step by step](docs/sparse-table-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `SparseTable` | Works out all rows. O(n log n) for n days. |
| `coldest_day` | The coldest day from one day to another, both included; the first one if there are several. Always O(1). |

The demo measures it, and prints:

```text
1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks
and to read all days of these ranges: best 1, average 95.2, worst 346 looks
coldest_day: always O(1), however long the range is
to make the table: always O(n log n), and so is its space
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `SparseTable`

```cpp
/** Works out all rows. O(n log n) for n days. */
SparseTable::SparseTable(const std::vector<int> &temperatures) : temperatures(temperatures) {
    fill(0);
}
```

From [sparse_table.cpp](src/sparse_table.cpp).

### `coldest_day`

```cpp
/** The coldest day from one day to another, both included; the first one if there are several. Always O(1). */
int SparseTable::coldest_day(int from, int to) const {
    if (from < 0 || to < from || to >= days()) {
        throw std::out_of_range("no such days in the table");
    }
    int row = power(to - from + 1);
    int width = days() - ranges(row) + 1;               /* how many days each range of this row has */
    return colder(answer(row, from), answer(row, to - width + 1));      /* from the first day on, and up to the last day */
}
```

From [sparse_table.cpp](src/sparse_table.cpp).

### The functions they use

```cpp
/** Filling the table, one row in each call, and asking it. */
#include "sparse_table.hpp"

#include <stdexcept>

/** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
static int power(int number) {
    return number < 2 ? 0 : 1 + power(number / 2);
}
```

```cpp
/** Makes one row, and leaves the rows after it to the next call. */
void SparseTable::fill(int k) {
    if (k > power(days())) {
        return;
    }
    std::vector<int> row;
    for (int day = 0; day + (1 << k) <= days(); day++) {
        row.push_back(k == 0 ? day : colder(answer(k - 1, day), answer(k - 1, day + (1 << (k - 1)))));
    }
    coldest.push_back(row);
    fill(k + 1);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows somebody who has written down the temperature of every day of a year. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [sparse_table.cpp](src/sparse_table.cpp) | Filling the table, one row in each call, and asking it. |
| [sparse_table.hpp](src/sparse_table.hpp) | The coldest day in any range of days, always after two looks. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_sparse_table.cpp](tests/test_sparse_table.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-sparse-table-v1](../03-sparse-table-v1) | with loops, for one type of element |
| **03-sparse-table-v2** | recursively, for one type of element (this project) |

---

Specialised. Before this: [Sparse Matrix](../../specialised/02-sparse-matrix) · Next: [Persistent List](../../specialised/04-persistent-list-v1) · [All projects](../../index.md)
