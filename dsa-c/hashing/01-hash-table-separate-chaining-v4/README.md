# Hash Table with Separate Chaining in C

**A library where a small sum with the letters of the title names the shelf, so nobody has to search.**

![Hash Table with Separate Chaining](docs/images/structure.svg)

A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.

The hash function turns a key into a number, and the remainder after dividing by the number of buckets gives the bucket. Keys that land in the same bucket share a chain, searched one node at a time. With more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on average. If every key landed in one bucket it would be one long list: O(n).

Chains are walked recursively: look at one node, then call the same function for the rest.

The table stores the addresses of keys and values, which the caller keeps.

## The example

A library's shelves, one shelf per first letter. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Looking along every shelf | 1,000 books in the order they arrived: finding one takes 500.5 comparisons on average |
| A sum that names the shelf | "Emma": E is 69, m is 109, m is 109, a is 97 |
| Two books, one shelf | Ivanhoe gives shelf 4 too, so the two make a chain: |
| More shelves | a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves |
| Changed and taken away | put Emma again, by Jane Austen: replaced, and there are still 7 books |
| Any key with a hash | a struct with a title and a year as the key: where is the 1815 Emma? basement |
| Good days and bad days | get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-table-separate-chaining-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search. Best and average O(1), worst O(n). |
| `grow` | Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). |
| `put` | Insertion, or replacement when the key is there. Average O(1), worst O(n). |
| `delete_key` | Deletion: whatever pointed at the node now points past it. Average O(1), worst O(n). |

The demo measures it, and prints:

```text
get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons
get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
get, put and delete: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely
space: O(n), with 2048 shelves for 1,000 books
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `get`

```c
/** Search. Best and average O(1), worst O(n). */
Status get(const HashTable *table, const void *key, const void **value) {
    const struct node *node = *find(table, &table->buckets[bucket_of(table, key)], key);
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    *value = node->value;
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### `grow`

```c
/** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
static Status grow(HashTable *table) {
    struct node **old = table->buckets;
    int old_capacity = table->capacity;
    struct node **bigger = calloc(2 * (size_t) old_capacity, sizeof *bigger);
    if (bigger == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->buckets = bigger;
    table->capacity = 2 * old_capacity;
    for (int b = 0; b < old_capacity; b++) {
        move_chain(table, old[b]);
    }
    free(old);
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### `put`

```c
/** Insertion, or replacement when the key is there. Average O(1), worst O(n). */
Status put(HashTable *table, const void *key, const void *value) {
    struct node *node = *find(table, &table->buckets[bucket_of(table, key)], key);
    if (node != NULL) {
        node->value = value;
        return STATUS_REPLACED;
    }
    if (4 * (table->size + 1) > 3 * table->capacity && grow(table) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->key = key;
    node->value = value;
    move(table, node);                          /* the new node goes first in its chain */
    table->size++;
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### `delete_key`

```c
/** Deletion: whatever pointed at the node now points past it. Average O(1), worst O(n). */
Status delete_key(HashTable *table, const void *key) {
    struct node **link = find(table, &table->buckets[bucket_of(table, key)], key);
    struct node *gone = *link;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *link = gone->next;
    free(gone);
    table->size--;
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### The functions they use

```c
/** The hash table's operations, with every chain walked recursively. */
#include "hash_table.h"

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
| [demo.c](src/demo.c) | Follows a small library that works out a book's shelf from its title instead of searching for it. |
| [hash_table.c](src/hash_table.c) | The hash table's operations, with every chain walked recursively. |
| [hash_table.h](src/hash_table.h) | A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_table.c](tests/test_hash_table.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-hash-table-separate-chaining-v1](../01-hash-table-separate-chaining-v1) | with loops, for one type of element |
| [01-hash-table-separate-chaining-v2](../01-hash-table-separate-chaining-v2) | recursively, for one type of element |
| [01-hash-table-separate-chaining-v3](../01-hash-table-separate-chaining-v3) | with loops, for any type of element |
| **01-hash-table-separate-chaining-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [Deque](../../stacks-and-queues/04-deque-v1) · Next: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · [All projects](../../index.md)
