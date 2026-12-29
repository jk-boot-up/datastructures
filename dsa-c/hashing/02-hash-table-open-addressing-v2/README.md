# Hash Table with Open Addressing in C

**A car park where the number plate names the bay, and a car whose bay is taken drives on to the next free one.**

![Hash Table with Open Addressing](docs/images/structure.svg)

A hash table with open addressing: every entry sits in the array itself, with no lists.

The hash gives a key's home slot. If another key is there, the next slot is tried, and the next, going round from the end to the beginning: linear probing. A search follows the same path and stops at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches walk on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.

The table stores the addresses of keys and values, which the caller keeps.

## The example

A car park: if your bay is taken, try the next one. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Where did I park? | with cars left anywhere, finding one means walking past half of them on average |
| The next bay along | KAB7 belongs in bay 3, which is free |
| A car leaves | RED4 drives off from bay 4, where the search for SUN8 begins |
| Getting full | with 6 of 8 bays taken, the free ones are hard to find |
| Any key with a hash | a struct with a street and a number as the key: the car for Mill Lane 14 is FOX1 |
| Good days and bad days | 1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at |

- **[The story, step by step](docs/hash-table-open-addressing-v2-explained.md)**, with a picture for each step and what the demo prints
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
| `rebuild` | Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). |
| `put` | Insertion, or replacement when the key is there. Average O(1), worst O(n). |
| `delete_key` | Deletion: the slot keeps a marker. Average O(1), worst O(n). |

The demo measures it, and prints:

```text
1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at
1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at
1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at
1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at
1,024 plates chosen to have one hash: best 1, average 512.5, worst 1024 bays looked at
get, put and delete: O(1) on average, O(n) at worst
space: O(n), all of it in one array, with no pointer for each entry
```

## The operations in code

### `get`

```c
/** Search. Best and average O(1), worst O(n). */
Status get(const HashTable *table, const void *key, const void **value) {
    int i = slot_of(table, key);
    if (i < 0) {
        return STATUS_NOT_FOUND;
    }
    *value = table->slots[i].value;
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### `rebuild`

```c
/** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
static Status rebuild(HashTable *table, int capacity) {
    Slot *old = table->slots;
    int old_capacity = table->capacity;
    Slot *fresh = calloc((size_t) capacity, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->slots = fresh;
    table->capacity = capacity;
    table->size = table->used = 0;
    for (int i = 0; i < old_capacity; i++) {
        if (old[i].state == SLOT_TAKEN) {
            place(table, old[i].key, old[i].value);
        }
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
    int i = slot_of(table, key);
    if (i >= 0) {
        table->slots[i].value = value;
        return STATUS_REPLACED;
    }
    if (4 * (table->used + 1) > 3 * table->capacity) {
        int capacity = 2 * table->size >= table->capacity ? 2 * table->capacity : table->capacity;
        if (rebuild(table, capacity) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    place(table, key, value);
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### `delete_key`

```c
/** Deletion: the slot keeps a marker. Average O(1), worst O(n). */
Status delete_key(HashTable *table, const void *key) {
    int i = slot_of(table, key);
    if (i < 0) {
        return STATUS_NOT_FOUND;
    }
    table->slots[i] = (Slot) {NULL, NULL, SLOT_LEFT};
    table->size--;
    return STATUS_OK;
}
```

From [hash_table.c](src/hash_table.c).

### The functions they use

```c
/** The hash table's operations: linear probing, markers for deleted entries, and rebuilding. */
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

```c
/** There is always an empty slot, so the walk ends. */
int slot_of(const HashTable *table, const void *key) {
    int i = home_of(table, key);
    while (table->slots[i].state != SLOT_EMPTY) {
        if (table->slots[i].state == SLOT_TAKEN && table->equal(table->slots[i].key, key)) {
            return i;
        }
        i = (i + 1) % table->capacity;          /* after the last slot comes slot 0 */
    }
    return -1;
}
```

```c
/** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
static void place(HashTable *table, const void *key, const void *value) {
    int i = home_of(table, key);
    while (table->slots[i].state == SLOT_TAKEN) {
        i = (i + 1) % table->capacity;
    }
    if (table->slots[i].state == SLOT_EMPTY) {
        table->used++;
    }
    table->slots[i] = (Slot) {key, value, SLOT_TAKEN};
    table->size++;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. |
| [hash_table.c](src/hash_table.c) | The hash table's operations: linear probing, markers for deleted entries, and rebuilding. |
| [hash_table.h](src/hash_table.h) | A hash table with open addressing: every entry sits in the array itself, with no lists. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_table.c](tests/test_hash_table.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-hash-table-open-addressing-v1](../02-hash-table-open-addressing-v1) | with loops, for one type of element |
| **02-hash-table-open-addressing-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · Next: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · [All projects](../../index.md)
