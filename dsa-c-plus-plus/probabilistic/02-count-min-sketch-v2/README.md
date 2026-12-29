# Count-Min Sketch in C++

**A small table of counters that tells which hashtags come most often.**

![Count-Min Sketch](docs/images/structure.svg)

A small table of counters that tells about how often each element has come, without storing the elements.

Each row has one counter for every element, but many elements share it. So a counter may be too large, because of the others, but it is never too small. The smallest of an element's counters is the best guess.

The element type needs a function hash_of(element).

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
| Any element with a hash | CountMinSketch&lt;Tag>: #rain in Spain 2, in France 1 |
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
| `add` | Counts an element once more. O(d) for d rows. Returns how often it has come now, or a little more. |
| `count` | How often an element has come, or a little more, but never less. O(d) for d rows. |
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

```cpp
/** Counts an element once more. O(d) for d rows. Returns how often it has come now, or a little more. */
long add(const V &element) {
    for (int row = 0; row < row_count; row++) {
        counters[place(row, column(element, row))]++;
    }
    return count(element);
}
```

From [count_min_sketch.hpp](src/count_min_sketch.hpp).

### `count`

```cpp
/** How often an element has come, or a little more, but never less. O(d) for d rows. */
long count(const V &element) const {
    long least = counter(0, column(element, 0));
    for (int row = 1; row < row_count; row++) {
        least = std::min(least, counter(row, column(element, row)));
    }
    return least;
}
```

From [count_min_sketch.hpp](src/count_min_sketch.hpp).

### `merge`

```cpp
/** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
void merge(const CountMinSketch &other) {
    if (other.row_count != row_count || other.column_count != column_count) {
        throw std::invalid_argument("the tables need the same size");
    }
    for (size_t i = 0; i < counters.size(); i++) {
        counters[i] += other.counters[i];
    }
}
```

From [count_min_sketch.hpp](src/count_min_sketch.hpp).

### The functions they use

```cpp
/** The column of an element in a row. The hash is mixed well, and in another way for each row, so it looks like chance. */
int column(const V &element, int row) const {
    std::uint32_t h = hash_of(element) + static_cast<std::uint32_t>(row) * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return static_cast<int>((h ^ h >> 16) % static_cast<std::uint32_t>(column_count));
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
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [count_min_sketch.hpp](src/count_min_sketch.hpp) | A small table of counters that tells about how often each element has come, without storing the elements. |
| [demo.cpp](src/demo.cpp) | Follows a social network that wants to know which hashtags are trending right now. |
| [hash.hpp](src/hash.hpp) | The hash function for strings. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_count_min_sketch.cpp](tests/test_count_min_sketch.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-count-min-sketch-v1](../02-count-min-sketch-v1) | with loops, for one type of element |
| **02-count-min-sketch-v2** | with loops, for any type of element (this project) |

---

Probabilistic. Before this: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · Next: [HyperLogLog](../../probabilistic/03-hyperloglog-v1) · [All projects](../../index.md)
