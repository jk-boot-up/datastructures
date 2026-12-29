# Hash Set in C

**A guest list that answers one question at once, is this name in, and never holds a name twice.**

![Hash Set](docs/images/structure.svg)

A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.

An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks along the chain first, which is why an element is never in the set twice. The buckets are doubled when there are more than 3 elements for every 4 of them, so the chains stay short.

Chains are walked recursively: look at one node, then call the same function for the rest.

The set stores the addresses of the elements, which the caller keeps.

## The example

The guest list at a party door: in or not. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A queue at the door | 1,000 names on paper, and each guest waits while the list is read: 500.5 names on average |
| Is this name in? | the family's list: {Dan, Ann, Ben, Cat} |
| Never in twice | add Ann: already in, and there are still 4 names |
| Two lists, one party | family: {Ann, Ben, Eve, Cat} |
| Any element with a hash | a set of structs holds 2 guests called Ann, from different streets |
| Good days and bad days | 1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons |

- **[The story, step by step](docs/hash-set-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `contains` | Is the element in the set? Best and average O(1), worst O(n). |
| `grow` | Doubles the buckets and puts every node in the bucket it now belongs in. O(n). |
| `add` | Puts the element in, if it is not in already. Average O(1), worst O(n). |
| `take_out` | Takes the element out: whatever pointed at its node now points past it. Average O(1), worst O(n). |
| `add_all` | Union: adds everything that is in the other set. O(m) on average. |
| `add_common` | Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. |

The demo measures it, and prints:

```text
1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons
1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons
1,024 names chosen to have one hash: best 1, average 512.5, worst 1024 comparisons
contains, add and take out: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average
space: O(n), one node for each name
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `contains`

```c
/** Is the element in the set? Best and average O(1), worst O(n). */
int contains(const HashSet *set, const void *element) {
    return *find(set, &set->buckets[bucket_of(set, element)], element) != NULL;
}
```

From [hash_set.c](src/hash_set.c).

### `grow`

```c
/** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
static Status grow(HashSet *set) {
    struct node **old = set->buckets;
    int old_capacity = set->capacity;
    struct node **bigger = calloc(2 * (size_t) old_capacity, sizeof *bigger);
    if (bigger == NULL) {
        return STATUS_NO_MEMORY;
    }
    set->buckets = bigger;
    set->capacity = 2 * old_capacity;
    for (int b = 0; b < old_capacity; b++) {
        for (struct node *node = old[b]; node != NULL;) {
            struct node *next = node->next;
            int to = bucket_of(set, node->element);
            node->next = bigger[to];
            bigger[to] = node;
            node = next;
        }
    }
    free(old);
    return STATUS_OK;
}
```

From [hash_set.c](src/hash_set.c).

### `add`

```c
/** Puts the element in, if it is not in already. Average O(1), worst O(n). */
Status add(HashSet *set, const void *element) {
    if (contains(set, element)) {
        return STATUS_ALREADY_IN;
    }
    if (4 * (set->size + 1) > 3 * set->capacity && grow(set) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    int b = bucket_of(set, element);
    node->element = element;
    node->next = set->buckets[b];
    set->buckets[b] = node;
    set->size++;
    return STATUS_OK;
}
```

From [hash_set.c](src/hash_set.c).

### `take_out`

```c
/** Takes the element out: whatever pointed at its node now points past it. Average O(1), worst O(n). */
Status take_out(HashSet *set, const void *element) {
    struct node **link = find(set, &set->buckets[bucket_of(set, element)], element);
    struct node *gone = *link;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *link = gone->next;
    free(gone);
    set->size--;
    return STATUS_OK;
}
```

From [hash_set.c](src/hash_set.c).

### `add_all`

```c
/** Union: adds everything that is in the other set. O(m) on average. */
Status add_all(HashSet *set, const HashSet *other) {
    for (int b = 0; b < other->capacity; b++) {
        if (add_chain(set, other->buckets[b], NULL) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    return STATUS_OK;
}
```

From [hash_set.c](src/hash_set.c).

### `add_common`

```c
/** Intersection: adds everything that is in both a and b. O(n) on average: one look in b for each of a. */
Status add_common(HashSet *set, const HashSet *a, const HashSet *b) {
    for (int bucket = 0; bucket < a->capacity; bucket++) {
        if (add_chain(set, a->buckets[bucket], b) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    return STATUS_OK;
}
```

From [hash_set.c](src/hash_set.c).

### The functions they use

```c
/** The hash set's operations, with every chain walked recursively. */
#include "hash_set.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *element) {
    unsigned h = 0;
    for (const char *c = element; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

```c
/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *element) {
    unsigned h = 0;
    for (const char *c = element; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}
```

```c
/** Adds the elements of a chain, or only those that are also in filter when there is one. */
static Status add_chain(HashSet *set, const struct node *node, const HashSet *filter) {
    if (node == NULL) {
        return STATUS_OK;
    }
    if ((filter == NULL || contains(filter, node->element)) && add(set, node->element) == STATUS_NO_MEMORY) {
        return STATUS_NO_MEMORY;
    }
    return add_chain(set, node->next, filter);
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the guest list at a party door: in or not, no name twice, and two lists made into one. |
| [hash_set.c](src/hash_set.c) | The hash set's operations, with every chain walked recursively. |
| [hash_set.h](src/hash_set.h) | A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_hash_set.c](tests/test_hash_set.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-hash-set-v1](../04-hash-set-v1) | with loops, for one type of element |
| [04-hash-set-v2](../04-hash-set-v2) | recursively, for one type of element |
| [04-hash-set-v3](../04-hash-set-v3) | with loops, for any type of element |
| **04-hash-set-v4** | recursively, for any type of element (this project) |

---

Hashing. Before this: [Cuckoo Hash Table](../../hashing/03-cuckoo-hash-table-v1) · Next: [LRU Cache](../../hashing/05-lru-cache-v1) · [All projects](../../index.md)
