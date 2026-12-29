# Sparse Table in C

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
| `create` | Works out all rows. O(n log n) for n days. |
| `coldest_day` | The first one if there are several. Always O(1). |

The demo measures it, and prints:

```text
1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks
and to read all days of these ranges: best 1, average 95.2, worst 346 looks
coldest_day: always O(1), however long the range is
to make the table: always O(n log n), and so is its space
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `create`

```c
/** Works out all rows. O(n log n) for n days. */
Status create(SparseTable *table, const int *temperatures, int days) {
    table->temperatures = temperatures;
    table->days = days;
    table->rows = days == 0 ? 0 : power(days) + 1;
    table->coldest = malloc(((size_t) table->rows * (size_t) days + 1) * sizeof *table->coldest);
    if (table->coldest == NULL) {
        return STATUS_NO_MEMORY;
    }
    fill(table, 0);
    return STATUS_OK;
}
```

From [sparse_table.c](src/sparse_table.c).

### `coldest_day`

```c
/** The first one if there are several. Always O(1). */
int coldest_day(const SparseTable *table, int from, int to) {
    if (from < 0 || to < from || to >= table->days) {
        return -1;
    }
    int row = power(to - from + 1);
    return colder(table, answer(table, row, from), answer(table, row, to - (1 << row) + 1));    /* from the first day on, and up to the last */
}
```

From [sparse_table.c](src/sparse_table.c).

### The functions they use

```c
/** Filling the table, one row in each call, and asking it. */
#include "sparse_table.h"

#include <stdlib.h>

/** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
static int power(int number) {
    return number < 2 ? 0 : 1 + power(number / 2);
}
```

```c
/** Makes one row, and leaves the rows after it to the next call. */
static void fill(SparseTable *table, int k) {
    if (k == table->rows) {
        return;
    }
    int *row = table->coldest + k * table->days;
    for (int day = 0; day < ranges(table, k); day++) {
        row[day] = k == 0 ? day : colder(table, answer(table, k - 1, day), answer(table, k - 1, day + (1 << (k - 1))));
    }
    fill(table, k + 1);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows somebody who has written down the temperature of every day of a year. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [sparse_table.c](src/sparse_table.c) | Filling the table, one row in each call, and asking it. |
| [sparse_table.h](src/sparse_table.h) | The coldest day in any range of days, always after two looks. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_sparse_table.c](tests/test_sparse_table.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-sparse-table-v1](../03-sparse-table-v1) | with loops, for one type of element |
| **03-sparse-table-v2** | recursively, for one type of element (this project) |

---

Specialised. Before this: [Sparse Matrix](../../specialised/02-sparse-matrix) · Next: [Persistent List](../../specialised/04-persistent-list-v1) · [All projects](../../index.md)
