# Suffix Array in C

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
| `create` | Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. |
| `count_phrase` | How often a phrase is in the text. O(m log n) for a phrase of m letters. |

The demo measures it, and prints:

```text
1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks
count_phrase and first_with: O(m log n), for a phrase of m letters in a text of n, at best and at worst
to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike
space: O(n), one number for each letter of the text
```

## The operations in code

### `create`

```c
/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
Status create(SuffixArray *endings, const char *text) {
    int n = (int) strlen(text);
    int *from = malloc(((size_t) n + 1) * sizeof *from);
    int *to = malloc(((size_t) n + 1) * sizeof *to);
    endings->text = text;
    endings->size = 0;
    endings->starts = NULL;
    if (from == NULL || to == NULL) {
        free(from);
        free(to);
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < n; i++) {
        from[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = left + width < n ? left + width : n;
            int right = left + 2 * width < n ? left + 2 * width : n;
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                int take_left = b == right || (a < middle && strcmp(text + from[a], text + from[b]) < 0);
                to[i] = take_left ? from[a++] : from[b++];
            }
        }
        int *other = from;
        from = to;
        to = other;
    }
    free(to);
    endings->size = n;
    endings->starts = from;
    return STATUS_OK;
}
```

From [suffix_array.c](src/suffix_array.c).

### `count_phrase`

```c
/** How often a phrase is in the text. O(m log n) for a phrase of m letters. */
int count_phrase(const SuffixArray *endings, const char *phrase) {
    return first_from(endings, phrase, 1) - first_from(endings, phrase, 0);
}
```

From [suffix_array.c](src/suffix_array.c).

### The functions they use

```c
/** Sorting the endings of a text, and searching in them. */
#include "suffix_array.h"

#include <stdlib.h>
#include <string.h>

/** Sorts all endings, by merging. O(n log n) comparisons, and each may have to read many letters. */
Status create(SuffixArray *endings, const char *text) {
    int n = (int) strlen(text);
    int *from = malloc(((size_t) n + 1) * sizeof *from);
    int *to = malloc(((size_t) n + 1) * sizeof *to);
    endings->text = text;
    endings->size = 0;
    endings->starts = NULL;
    if (from == NULL || to == NULL) {
        free(from);
        free(to);
        return STATUS_NO_MEMORY;
    }
    for (int i = 0; i < n; i++) {
        from[i] = i;
    }
    for (int width = 1; width < n; width *= 2) {        /* sorted parts of 1, 2, 4, ... become parts of 2, 4, 8, ... */
        for (int left = 0; left < n; left += 2 * width) {
            int middle = left + width < n ? left + width : n;
            int right = left + 2 * width < n ? left + 2 * width : n;
            int a = left, b = middle;
            for (int i = left; i < right; i++) {
                int take_left = b == right || (a < middle && strcmp(text + from[a], text + from[b]) < 0);
                to[i] = take_left ? from[a++] : from[b++];
            }
        }
        int *other = from;
        from = to;
        to = other;
    }
    free(to);
    endings->size = n;
    endings->starts = from;
    return STATUS_OK;
}
```

```c
/** The rank of the first ending that begins with the phrase or comes after it; or, with after, only comes after it. */
static int first_from(const SuffixArray *endings, const char *phrase, int after) {
    int low = 0, high = endings->size;
    size_t m = strlen(phrase);
    while (low < high) {
        int middle = (low + high) / 2;
        int order = strncmp(endings->text + endings->starts[middle], phrase, m);
        if (order < 0 || (after && order == 0)) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}
```

```c
/** Two endings that share a phrase are neighbours, so it is enough to compare each ending with the next one. */
int longest_repeated(const SuffixArray *endings, int *place) {
    int longest = 0;
    *place = 0;
    for (int rank = 1; rank < endings->size; rank++) {
        const char *one = endings->text + endings->starts[rank - 1], *other = endings->text + endings->starts[rank];
        int same = 0;
        while (one[same] != '\0' && one[same] == other[same]) {
            same++;
        }
        if (same > longest) {
            longest = same;
            *place = endings->starts[rank];
        }
    }
    return longest;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a reader who looks for phrases in a book, wherever they begin. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [suffix_array.c](src/suffix_array.c) | Sorting the endings of a text, and searching in them. |
| [suffix_array.h](src/suffix_array.h) | All endings of a text, sorted as in a dictionary, so that any phrase in it is found quickly. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_suffix_array.c](tests/test_suffix_array.c) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Rope](../../strings/02-rope-v1) · Next: [Inverted Index](../../strings/04-inverted-index) · [All projects](../../index.md)
