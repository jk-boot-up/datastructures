# Inverted Index in C

**For each word, the list of the pages it is on, like the index at the back of a book.**

![Inverted Index](docs/images/structure.svg)

An index as at the back of a book: for each word, the list of the pages it is on.

The words are kept in a hash table, so each one is found at once. The pages are added in order, so every list is sorted, and two lists can be walked side by side to find the pages with both words.

## The example

A book's index at the back, built by a program. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A cookbook without an index | page 1: Apple pie with cream |
| The index at the back | so go through the book once, and write down for each word on which pages it is |
| Looking up a word | apple is on the pages 1, 2, 5 |
| Two words at once | apples and cream: apple 1, 2, 5 and cream 1, 4, 5 |
| One more page | page 6 is about pear cake with cream, cream, and more cream |
| Good days and bad days | a book with 1,000 pages and 100,000 words, 1000 of them different |

- **[The story, step by step](docs/inverted-index-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `add_page` | Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. |
| `find_word` | The entry of a word, or NULL when it is nowhere in the book. Average O(1). |
| `pages_with_both` | Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. |
| `sort_words` | A heap sort, as the words are printed at the back of the book. O(w log w) for w words. |

The demo measures it, and prints:

```text
each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000
pages with two words: best 137, average 169.9, worst 179 steps
find_word: best and average O(1), worst O(w) for w words, when all are in the same bucket
pages_with_both: O(a + b), for words on a and on b pages; add_page: O(1) on average for each word
space: O(p), one number for each word on each page
```

## The operations in code

### `add_page`

```c
/** Reads a page, word by word. Capital letters count as small ones. O(1) on average for each word. */
Status add_page(InvertedIndex *index, const char *text) {
    Status status = STATUS_OK;
    index->pages++;
    while (*text != '\0' && status == STATUS_OK) {
        size_t length = 0;
        while (isalpha((unsigned char) text[length])) {
            length++;
        }
        if (length > 0) {
            status = add(index, text, length);
            text += length;
        } else {
            text++;
        }
    }
    return status;
}
```

From [inverted_index.c](src/inverted_index.c).

### `find_word`

```c
/** The entry of a word, or NULL when it is nowhere in the book. Average O(1). */
const struct entry *find_word(const InvertedIndex *index, const char *word) {
    const struct entry *e = *bucket_of(index, word, strlen(word));
    while (e != NULL && strcmp(e->word, word) != 0) {
        e = e->next;
    }
    return e;
}
```

From [inverted_index.c](src/inverted_index.c).

### `pages_with_both`

```c
/** Always goes on in the list whose page has the smaller number. O(a + b) for a and b pages. */
int pages_with_both(const InvertedIndex *index, const char *word, const char *other, int *found) {
    const struct entry *a = find_word(index, word), *b = find_word(index, other);
    int n = 0;
    if (a == NULL || b == NULL) {
        return n;
    }
    for (int i = 0, k = 0; i < a->count && k < b->count; ) {
        int difference = a->pages[i] - b->pages[k];
        if (difference == 0) {
            found[n++] = a->pages[i];
        }
        i += difference <= 0;
        k += difference >= 0;
    }
    return n;
}
```

From [inverted_index.c](src/inverted_index.c).

### `sort_words`

```c
/** A heap sort, as the words are printed at the back of the book. O(w log w) for w words. */
void sort_words(const InvertedIndex *index, const struct entry **all) {
    int n = 0;
    for (int b = 0; b < index->bucket_count; b++) {
        for (const struct entry *e = index->buckets[b]; e != NULL; e = e->next) {
            all[n++] = e;
        }
    }
    for (int i = n / 2 - 1; i >= 0; i--) {
        sink(all, i, n);
    }
    for (int last = n - 1; last > 0; last--) {
        const struct entry *e = all[0];
        all[0] = all[last];
        all[last] = e;
        sink(all, 0, last);
    }
}
```

From [inverted_index.c](src/inverted_index.c).

### The functions they use

```c
/** Reading the pages of a book, and looking words up. */
#include "inverted_index.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

Status create(InvertedIndex *index) {
    index->bucket_count = 8;
    index->words = index->pages = 0;
    index->buckets = calloc((size_t) index->bucket_count, sizeof *index->buckets);
    return index->buckets == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}
```

```c
/** Compares a word of the index with the letters of a page, where capital letters count as small ones. */
static int same_word(const char *word, const char *letters, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (word[i] != tolower((unsigned char) letters[i])) {
            return 0;
        }
    }
    return word[length] == '\0';
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a program that makes the index at the back of a small cookbook. |
| [inverted_index.c](src/inverted_index.c) | Reading the pages of a book, and looking words up. |
| [inverted_index.h](src/inverted_index.h) | An index as at the back of a book: for each word, the list of the pages it is on. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_inverted_index.c](tests/test_inverted_index.c) | The tests: every behaviour of the structure, and its edge cases |

---

Strings and text. Before this: [Suffix Array](../../strings/03-suffix-array) · Next: [Bloom Filter](../../probabilistic/01-bloom-filter-v1) · [All projects](../../index.md)
