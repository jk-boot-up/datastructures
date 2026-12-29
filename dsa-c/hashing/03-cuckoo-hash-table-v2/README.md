# Cuckoo Hash Table in C

**A cloakroom where each coat can only be in one of two lockers, so two looks always settle it.**

![Cuckoo Hash Table](docs/images/structure.svg)

A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.

A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out, as a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push out another. When that goes on too long, both rows are doubled and every entry is placed again.

The table stores the addresses of keys and values, which the caller keeps.

## The example

Two possible lockers per coat; a newcomer can move one along. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A quick table with slow days | in an ordinary hash table, unlucky keys pile up, and one search may walk past them all |
| Two lockers for every guest | Ann has locker A1 or B2 |
| Pushed out, like an egg from a nest | Dan has locker A1 or B0 |
| Three coats, two lockers | Ida has locker A6 or B2 |
| Any key with a hash | whole numbers as keys, by ticket number: 107 hangs on the right wall |
| Good days and bad days | get among 1,000: best 1, average 1.3, worst 2 looks |

- **[The story, step by step](docs/cuckoo-hash-table-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Search. Two looks at most: O(1) in every case. |
| `grow` | Doubles both rows, as often as it takes for every entry to find a slot. O(n). |
| `put` | Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow. |
| `delete_key` | Deletion: empties the slot. O(1) in every case. |

The demo measures it, and prints:

```text
get among 1,000: best 1, average 1.3, worst 2 looks
put, 1,000 times: best 0, average 1.7, worst 33 moves before it fits or the rows grow
get and delete: O(1) even in the worst case; put: O(1) on average, O(n) at worst
space: O(n), with 4096 lockers for 1,000 coats: more than half must stay empty, or the moves never end
```

## The operations in code

### `get`

```c
/** Search. Two looks at most: O(1) in every case. */
Status get(const CuckooHashTable *table, const void *key, const void **value) {
    for (int row = 0; row < 2; row++) {
        const Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            *value = slot->value;
            return STATUS_OK;
        }
    }
    return STATUS_NOT_FOUND;
}
```

From [cuckoo_hash_table.c](src/cuckoo_hash_table.c).

### `grow`

```c
/** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
static Status grow(CuckooHashTable *table) {
    Slot *old = table->rows[0];
    int old_slots = 2 * table->capacity, all_placed = 0;
    for (int capacity = 2 * table->capacity; !all_placed; capacity *= 2) {
        Slot *failed_try = table->rows[0] == old ? NULL : table->rows[0];
        if (make_rows(table, capacity) != STATUS_OK) {
            free(failed_try);
            table->rows[0] = old;               /* no memory: back to how it was */
            table->rows[1] = old + old_slots / 2;
            table->capacity = old_slots / 2;
            return STATUS_NO_MEMORY;
        }
        free(failed_try);
        all_placed = 1;
        for (int i = 0; i < old_slots && all_placed; i++) {
            Slot entry = old[i];
            all_placed = entry.key == NULL || place(table, &entry);
        }
    }
    free(old);
    return STATUS_OK;
}
```

From [cuckoo_hash_table.c](src/cuckoo_hash_table.c).

### `put`

```c
/** Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow. */
Status put(CuckooHashTable *table, const void *key, const void *value) {
    int same_hash = 0;
    for (int row = 0; row < 2; row++) {
        Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            slot->value = value;
            return STATUS_REPLACED;
        }
        slot = &table->rows[row][slot_of(table, row, key)];
        same_hash += slot->key != NULL && hash_of(table, slot->key) == hash_of(table, key);
    }
    if (same_hash == 2) {
        return STATUS_SAME_HASH;
    }
    Slot entry = {key, value};
    while (!place(table, &entry)) {
        if (grow(table) != STATUS_OK) {
            return STATUS_NO_MEMORY;            /* the entry left over is lost: the caller must stop here */
        }
    }
    table->size++;
    return STATUS_OK;
}
```

From [cuckoo_hash_table.c](src/cuckoo_hash_table.c).

### `delete_key`

```c
/** Deletion: empties the slot. O(1) in every case. */
Status delete_key(CuckooHashTable *table, const void *key) {
    for (int row = 0; row < 2; row++) {
        Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            *slot = (Slot) {NULL, NULL};
            table->size--;
            return STATUS_OK;
        }
    }
    return STATUS_NOT_FOUND;
}
```

From [cuckoo_hash_table.c](src/cuckoo_hash_table.c).

### The functions they use

```c
/** The cuckoo hash table's operations: two looks to search, and pushing out to insert. */
#include "cuckoo_hash_table.h"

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
/** Two rows in one block: row 1 starts where row 0 ends. */
static Status make_rows(CuckooHashTable *table, int capacity) {
    Slot *block = calloc(2 * (size_t) capacity, sizeof *block);     /* calloc: every key starts as NULL */
    if (block == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->rows[0] = block;
    table->rows[1] = block + capacity;
    table->capacity = capacity;
    return STATUS_OK;
}
```

```c
/** The slot of a row that holds the key, or NULL. */
static Slot *holds(const CuckooHashTable *table, int row, const void *key) {
    Slot *slot = &table->rows[row][slot_of(table, row, key)];
    return slot->key != NULL && table->equal(slot->key, key) ? slot : NULL;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [cuckoo_hash_table.c](src/cuckoo_hash_table.c) | The cuckoo hash table's operations: two looks to search, and pushing out to insert. |
| [cuckoo_hash_table.h](src/cuckoo_hash_table.h) | A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row. |
| [demo.c](src/demo.c) | Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_cuckoo_hash_table.c](tests/test_cuckoo_hash_table.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-cuckoo-hash-table-v1](../03-cuckoo-hash-table-v1) | with loops, for one type of element |
| **03-cuckoo-hash-table-v2** | with loops, for any type of element (this project) |

---

Hashing. Before this: [Hash Table with Open Addressing](../../hashing/02-hash-table-open-addressing-v1) · Next: [Hash Set](../../hashing/04-hash-set-v1) · [All projects](../../index.md)
