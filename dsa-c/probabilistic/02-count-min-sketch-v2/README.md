# Count-Min Sketch in C

**A small table of counters that tells which hashtags come most often.**

![Count-Min Sketch](docs/images/structure.svg)

A small table of counters that tells about how often each element has come, without storing the elements.

Each row has one counter for every element, but many elements share it. So a counter may be too large, because of the others, but it is never too small. The smallest of an element's counters is the best guess.

The table works for any type of element: it only needs a function that makes a hash of one.

## The example

Which hashtags are trending right now?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Which hashtags are trending? | many posts come in every second, each with a hashtag, and we want to know which ones come most often |
| A small table of counters | so take a table that never grows, here with 3 rows and 8 columns |
| Tags share a counter | now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon |
| The smallest one is the best | how often was #rain there? its counters are 5, 12 and 5 |
| Two countries | another country has counted in a table of its own, 2 posts with #rain |
| What is trending now? | 100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns |
| Any element with a hash | a table for tags in a country: #rain in Spain 2, in France 1 |
| Good days and bad days | 1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43 |

- **[The story, step by step](docs/count-min-sketch-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add` | Counts an element once more. O(d) for d rows. |
| `count` | The smallest of the counters of an element. O(d) for d rows. |
| `merge` | Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). |

The demo measures it, and prints:

```text
1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43
asking for 1,000 tags: best 4, average 4.0, worst 4 looks at a counter
add and count: always O(d) for d rows; merge: always O(w d) for w columns
space: O(w d), 8,000 counters here, and it never grows
```

## The operations in code

### `add`

```c
/** Counts an element once more. O(d) for d rows. */
long add(CountMinSketch *table, const void *element) {
    for (int row = 0; row < table->rows; row++) {
        table->counters[row * table->columns + column_of(table, element, row)]++;
    }
    return count(table, element);
}
```

From [count_min_sketch.c](src/count_min_sketch.c).

### `count`

```c
/** The smallest of the counters of an element. O(d) for d rows. */
long count(const CountMinSketch *table, const void *element) {
    long least = counter(table, 0, column_of(table, element, 0));
    for (int row = 1; row < table->rows; row++) {
        long next = counter(table, row, column_of(table, element, row));
        least = next < least ? next : least;
    }
    return least;
}
```

From [count_min_sketch.c](src/count_min_sketch.c).

### `merge`

```c
/** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
Status merge(CountMinSketch *table, const CountMinSketch *other) {
    if (other->rows != table->rows || other->columns != table->columns) {
        return STATUS_BAD_SIZE;
    }
    for (int i = 0; i < table->rows * table->columns; i++) {
        table->counters[i] += other->counters[i];
    }
    return STATUS_OK;
}
```

From [count_min_sketch.c](src/count_min_sketch.c).

### The functions they use

```c
/** Counting in a small table. */
#include "count_min_sketch.h"

#include <stdint.h>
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
/** The column of an element in a row. The hash is mixed well, and in another way for each row, so it looks like chance. */
int column_of(const CountMinSketch *table, const void *element, int row) {
    uint32_t h = table->hash(element) + (uint32_t) row * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return (int) ((h ^ h >> 16) % (uint32_t) table->columns);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [count_min_sketch.c](src/count_min_sketch.c) | Counting in a small table. |
| [count_min_sketch.h](src/count_min_sketch.h) | A small table of counters that tells about how often each element has come, without storing the elements. |
| [demo.c](src/demo.c) | Follows a social network that wants to know which hashtags are trending right now. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_count_min_sketch.c](tests/test_count_min_sketch.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-count-min-sketch-v1](../02-count-min-sketch-v1) | with loops, for one type of element |
| **02-count-min-sketch-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · Next: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · [All projects](../../index.md)
