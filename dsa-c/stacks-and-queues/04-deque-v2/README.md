# Deque in C

**A doctor's waiting room where an urgent patient may join at the front: a line with two open ends.**

![Deque](docs/images/structure.svg)

A deque (double-ended queue) of any type: elements join and leave at both ends.

The elements sit in a circular array: front is the index of the first one, and position i is arr[(front + i) % capacity]. Inserting at the front steps front back one place, wrapping from index 0 to the last index, so nothing is shifted at either end. A full array is replaced by one twice as big: that insert is O(n), but it is rare, so an insert is O(1) amortised.

Any type is held through void *: the deque stores addresses, and the caller keeps the elements.

## The example

A hospital waiting room where urgent cases join at the front. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Someone urgent arrives | waiting: Ann, Ben, Cara; then Dev arrives and cannot wait |
| A line with two open ends | three join at the rear: \| Ann (34) \| Ben (61) \| Cara (8) \| - \|, front at index 0 |
| The room is full | Eve needs a fifth place: 4 copies into an array of 8 |
| Seen, and gone home | delete_front gives Dev (70): the doctor calls the next patient |
| A stack and a queue in one | insert_rear with delete_rear is a stack: 1, 2, 3 go in and 3 comes out |
| Good days and bad days | 1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies |

- **[The story, step by step](docs/deque-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `grow_if_full` | Replaces a full array with one twice as big, copying the elements in order from index 0. O(n). realloc would not do: it keeps every element at its old index, and a wrapped deque would break. |
| `insert_front` | Insertion at the front: step front back one place and write there. O(1) amortised, O(n) worst case. |
| `insert_rear` | Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. |
| `delete_front` | Deletion at the front: front moves on one place. O(1) in every case. |
| `delete_rear` | Deletion at the rear: there is one element fewer. O(1) in every case. |
| `get_front` | The element at the front, left where it is. O(1). |
| `get_rear` | The element at the rear, left where it is. O(1). |
| `display` | Display: every element from the front to the rear. O(n). |

The demo measures it, and prints:

```text
1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies
delete, front and rear: 1 step in the best, average and worst case
space: O(n), with at most about half of the places empty while it only grows
```

## The operations in code

### `grow_if_full`

```c
/**
 * Replaces a full array with one twice as big, copying the elements in order from index 0. O(n).
 * realloc would not do: it keeps every element at its old index, and a wrapped deque would break.
 */
static int grow_if_full(Deque *d) {
    if (d->size < d->capacity) {
        return 1;
    }
    const void **bigger = malloc((size_t) (2 * d->capacity) * sizeof *bigger);
    if (bigger == NULL) {
        return 0;
    }
    for (int i = 0; i < d->size; i++) {
        bigger[i] = d->arr[(d->front + i) % d->capacity];
    }
    free(d->arr);
    d->arr = bigger;
    d->capacity *= 2;
    d->front = 0;
    return 1;
}
```

From [deque.c](src/deque.c).

### `insert_front`

```c
/** Insertion at the front: step front back one place and write there. O(1) amortised, O(n) worst case. */
Status insert_front(Deque *d, const void *value) {
    if (!grow_if_full(d)) {
        return STATUS_NO_MEMORY;
    }
    d->front = (d->front - 1 + d->capacity) % d->capacity;      /* the % of a negative number is negative */
    d->arr[d->front] = value;
    d->size++;
    return STATUS_OK;
}
```

From [deque.c](src/deque.c).

### `insert_rear`

```c
/** Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. */
Status insert_rear(Deque *d, const void *value) {
    if (!grow_if_full(d)) {
        return STATUS_NO_MEMORY;
    }
    d->arr[(d->front + d->size) % d->capacity] = value;
    d->size++;
    return STATUS_OK;
}
```

From [deque.c](src/deque.c).

### `delete_front`

```c
/** Deletion at the front: front moves on one place. O(1) in every case. */
Status delete_front(Deque *d, const void **value) {
    if (get_front(d, value) == STATUS_UNDERFLOW) {
        return STATUS_UNDERFLOW;
    }
    d->front = (d->front + 1) % d->capacity;
    d->size--;
    return STATUS_OK;
}
```

From [deque.c](src/deque.c).

### `delete_rear`

```c
/** Deletion at the rear: there is one element fewer. O(1) in every case. */
Status delete_rear(Deque *d, const void **value) {
    if (get_rear(d, value) == STATUS_UNDERFLOW) {
        return STATUS_UNDERFLOW;
    }
    d->size--;
    return STATUS_OK;
}
```

From [deque.c](src/deque.c).

### `get_front`

```c
/** The element at the front, left where it is. O(1). */
Status get_front(const Deque *d, const void **value) {
    if (is_empty(d)) {
        return STATUS_UNDERFLOW;
    }
    *value = d->arr[d->front];
    return STATUS_OK;
}
```

From [deque.c](src/deque.c).

### The functions they use

```c
/** The deque's operations: both ends move round one circular array. */
#include "deque.h"

#include <stdio.h>
#include <stdlib.h>

int create(Deque *d, int capacity) {
    d->arr = malloc((size_t) capacity * sizeof *d->arr);
    d->capacity = capacity;
    d->front = d->size = 0;
    return d->arr != NULL;
}
```

```c
/** The array as it lies in memory, "-" for a place not in use. */
void display_places(const Deque *d, PrintFn print) {
    printf("|");
    for (int i = 0; i < d->capacity; i++) {
        printf(" ");
        if ((i - d->front + d->capacity) % d->capacity < d->size) {
            print(d->arr[i]);
        } else {
            printf("-");
        }
        printf(" |");
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. |
| [deque.c](src/deque.c) | The deque's operations: both ends move round one circular array. |
| [deque.h](src/deque.h) | A deque (double-ended queue) of any type: elements join and leave at both ends. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_deque.c](tests/test_deque.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-deque-v1](../04-deque-v1) | with loops, for one type of element |
| **04-deque-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · Next: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · [All projects](../../index.md)
