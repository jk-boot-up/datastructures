# Suffix Array in C++

**Sort all endings of a text as in a dictionary, and any phrase is found by halves.**

![Suffix Array](docs/images/structure.svg)

All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly.

An ending begins at one place and goes on to the end of the text. Only the places are stored. A phrase can begin anywhere, and then it is the beginning of an ending. All endings that begin with it stand next to each other.

## The example

Finding a phrase anywhere in a book. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A phrase can begin anywhere | a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word |
| All endings of a text | take the text banana; it has 6 endings, one from each letter on: |
| Sorted as in a dictionary | 5 a |
| Finding a phrase | where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary |
| What is there twice | endings that begin alike are neighbours, so compare each one with the next |
| Good days and bad days | a book with 5130 letters: treasure is at 3994, after 24 looks, and reading up to it takes 3994 |

- **[The story, step by step](docs/suffix-array-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `SuffixArray` | Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. |
| `count` | How often a phrase is in the text. O(m log n) for a phrase of m letters. |

The demo measures it, and prints:

```text
1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks
count and first: O(m log n), for a phrase of m letters in a text of n, at best and at worst
to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike
space: O(n), one number for each letter of the text
```

## The operations in code

### `SuffixArray`

```cpp
/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
SuffixArray::SuffixArray(const std::string &text) : text(text), n(static_cast<int>(text.size())), starts(new int[n]) {
    int *merged = new int[n];
    for (int i = 0; i < n; i++) {
        starts[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = std::min(left + width, n), right = std::min(left + 2 * width, n);
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                bool take_left = b == right || (a < middle && ends_before(starts[a], starts[b]));
                merged[i] = take_left ? starts[a++] : starts[b++];
            }
        }
        std::swap(starts, merged);
    }
    delete[] merged;
}
```

From [suffix_array.cpp](src/suffix_array.cpp).

### `count`

```cpp
/** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
int SuffixArray::count(const std::string &phrase) const {
    return first_from(phrase, true) - first_from(phrase, false);
}
```

From [suffix_array.cpp](src/suffix_array.cpp).

### The functions they use

```cpp
/** Sorting the endings of a text, and searching in them. */
#include "suffix_array.hpp"

#include <algorithm>

/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
SuffixArray::SuffixArray(const std::string &text) : text(text), n(static_cast<int>(text.size())), starts(new int[n]) {
    int *merged = new int[n];
    for (int i = 0; i < n; i++) {
        starts[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = std::min(left + width, n), right = std::min(left + 2 * width, n);
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                bool take_left = b == right || (a < middle && ends_before(starts[a], starts[b]));
                merged[i] = take_left ? starts[a++] : starts[b++];
            }
        }
        std::swap(starts, merged);
    }
    delete[] merged;
}
```

```cpp
/**
 * The longest phrase that is there at least twice. Two endings that share it are neighbours, so it is enough to
 * compare each ending with the next one.
 */
std::string SuffixArray::longest_repeated() const {
    int place = 0, longest = 0;
    for (int rank = 1; rank < n; rank++) {
        int same = shared_letters(starts[rank - 1], starts[rank]);
        if (same > longest) {
            longest = same;
            place = starts[rank];
        }
    }
    return text.substr(static_cast<size_t>(place), static_cast<size_t>(longest));
}
```

```cpp
/** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
int SuffixArray::first_from(const std::string &phrase, bool after) const {
    int low = 0, high = n;
    while (low < high) {
        int middle = (low + high) / 2;
        int order = compare(starts[middle], phrase);
        if (order < 0 || (after && order == 0)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}
```

```cpp
/** Below 0, 0 or above 0 when the ending comes before the phrase, begins with it, or comes after it. */
int SuffixArray::compare(int start, const std::string &phrase) const {
    return text.compare(static_cast<size_t>(start), phrase.size(), phrase);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a reader who looks for phrases in a book, wherever they begin. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [suffix_array.cpp](src/suffix_array.cpp) | Sorting the endings of a text, and searching in them. |
| [suffix_array.hpp](src/suffix_array.hpp) | All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_suffix_array.cpp](tests/test_suffix_array.cpp) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Rope](../../strings/02-rope-v1) · Next: [Inverted Index](../../strings/04-inverted-index) · [All projects](../../index.md)
