# LRU Cache in C

**A desk with room for three books: when a fourth is needed, the one unread for longest goes back to the library.**

![LRU Cache](docs/images/structure.svg)

A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.

Two structures share the same entries. A hash table finds an entry by its key in one step on average. A doubly linked list keeps the entries in order of use, so an entry that is used can be unlinked from the middle and put at the newest end, and the oldest dropped, each in one step. Neither alone would do: the table has no order, and the list has no quick way to find a key.

The cache stores the addresses of keys and values, which the caller keeps.

## The example

A small desk that keeps only the books you used most recently. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| The library is far away | every book is in the library, but fetching one takes a long walk |
| Three books on the desk | read Emma: fetched from the library; newest to oldest: Emma |
| Reading one again | read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula |
| A fourth book | read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses |
| Two structures, one set of books | a hash table alone finds a book in one step, but cannot say which is the oldest |
| Any key, any value | numbers as keys and structs as values, with room for two: adding 103 drops 102, and get 102 is a miss |
| Good days and bad days | 1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk |

- **[The story, step by step](docs/lru-cache-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `unlink_entry` | Takes an entry out of the line: its two neighbours are linked to each other. O(1). |
| `get` | Search. Average O(1), worst O(n). |
| `put` | Insertion, or replacement when the key is there. Average O(1), worst O(n). |

The demo measures it, and prints:

```text
finding one of 1,000: best 1, average 1.3, worst 2 comparisons
get and put: O(1) on average, O(n) if every key has the same hash
space: O(capacity), three pointers for each entry, however many books the library has
```

## The operations in code

### `unlink_entry`

```c
/** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
static void unlink_entry(LruCache *cache, struct entry *entry) {
    if (entry->newer == NULL) {
        cache->newest = entry->older;
    } else {
        entry->newer->older = entry->older;
    }
    if (entry->older == NULL) {
        cache->oldest = entry->newer;
    } else {
        entry->older->newer = entry->newer;
    }
}
```

From [lru_cache.c](src/lru_cache.c).

### `get`

```c
/** Search. Average O(1), worst O(n). */
Status get(LruCache *cache, const void *key, const void **value) {
    struct entry *entry = find(cache, key);
    if (entry == NULL) {
        return STATUS_MISS;
    }
    unlink_entry(cache, entry);
    link_as_newest(cache, entry);
    *value = entry->value;
    return STATUS_OK;
}
```

From [lru_cache.c](src/lru_cache.c).

### `put`

```c
/** Insertion, or replacement when the key is there. Average O(1), worst O(n). */
Status put(LruCache *cache, const void *key, const void *value) {
    struct entry *entry = find(cache, key);
    if (entry != NULL) {
        entry->value = value;
        unlink_entry(cache, entry);
        link_as_newest(cache, entry);
        return STATUS_OK;
    }
    entry = malloc(sizeof *entry);
    if (entry == NULL) {
        return STATUS_NO_MEMORY;
    }
    if (cache->size == cache->capacity) {
        drop_oldest(cache);
    }
    int b = bucket_of(cache, key);
    entry->key = key;
    entry->value = value;
    entry->next_in_chain = cache->buckets[b];
    cache->buckets[b] = entry;
    link_as_newest(cache, entry);
    cache->size++;
    return STATUS_OK;
}
```

From [lru_cache.c](src/lru_cache.c).

### The functions they use

```c
/** The cache's operations: a hash table to find an entry, and a doubly linked list to keep the order of use. */
#include "lru_cache.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *key) {
    unsigned h = 0;
    for (const char *c = key; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

```c
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *key) {
    unsigned h = 0;
    for (const char *c = key; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a small desk that has room for three books, and what happens when a fourth is fetched. |
| [lru_cache.c](src/lru_cache.c) | The cache's operations: a hash table to find an entry, and a doubly linked list to keep the order of use. |
| [lru_cache.h](src/lru_cache.h) | A cache that holds a fixed number of entries and, when it is full, drops the least recently used one. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_lru_cache.c](tests/test_lru_cache.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [05-lru-cache-v1](../05-lru-cache-v1) | with loops, for one type of element |
| **05-lru-cache-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Set](../../hashing/04-hash-set-v1) · Next: [Consistent Hash Ring](../../hashing/06-consistent-hash-ring-v1) · [All projects](../../index.md)
