# Binary Heap in C

**An emergency department: only the most urgent patient has to be found at once, so a little order is enough.**

![Binary Heap](docs/images/structure.svg)

A binary heap: the smallest element is always at the front, and nothing else is promised.

It is a binary tree in which no element is smaller than the one above it. Every row is full, except that the last one may still be filling from the left. Such a tree has no gaps, so it needs no pointers and is kept in an array, row after row: the element above place i is at (i - 1) / 2, and the two below it are at 2i + 1 and 2i + 2.

A new element starts at the end and climbs while it is smaller than the one above. When the first one is taken, the last takes its place and sinks while one below it is smaller. Both ways are at most as long as the tree is high. Climbing and sinking are written recursively, one call for each row.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

A hospital emergency department: the most urgent first. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Who is seen next? | in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait |
| Only the front has to be right | nobody asks who is fifth; only who is first has to be known, so a little order is enough |
| A tree without pointers | every row is full before the next begins, so the rows fit in an array without gaps: [3, 4, 7, 6, 5, 8] |
| Somebody very urgent | a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above |
| The first is called in | 1 leaves, and the last one, 7, takes the empty place at the front |
| A whole bus at once | seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4 |
| Any element with an order | a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6 |
| Good days and bad days | 1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves |

- **[The story, step by step](docs/binary-heap-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `create_from` | A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). |
| `insert` | Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. |
| `get_first` | The smallest element, which stays in the heap. O(1). |
| `remove_first` | Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n). |

The demo measures it, and prints:

```text
1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves
and each called in: best 0, average 7.3, worst 9 moves
first: O(1); insert: O(1) on average, O(log n) at worst; remove_first: O(log n); all at once: O(n)
finding any other patient: O(n), because only the front is in order
space: O(n), one array and no pointers
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `create_from`

```c
/** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
Status create_from(BinaryHeap *heap, const void *const *values, int n, CompareFn compare) {
    create(heap, compare);
    if (n == 0) {
        return STATUS_OK;
    }
    heap->arr = malloc((size_t) n * sizeof *heap->arr);
    if (heap->arr == NULL) {
        return STATUS_NO_MEMORY;
    }
    heap->capacity = heap->size = n;
    for (int i = 0; i < n; i++) {
        heap->arr[i] = values[i];
    }
    for (int place = n / 2 - 1; place >= 0; place--) {
        sink(heap, place, heap->arr[place]);
    }
    return STATUS_OK;
}
```

From [binary_heap.c](src/binary_heap.c).

### `insert`

```c
/** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
Status insert(BinaryHeap *heap, const void *value) {
    if (heap->size == heap->capacity) {
        int capacity = heap->capacity == 0 ? 8 : 2 * heap->capacity;
        const void **bigger = realloc(heap->arr, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            return STATUS_NO_MEMORY;            /* the old array is still there, and still correct */
        }
        heap->arr = bigger;
        heap->capacity = capacity;
    }
    heap->size++;
    climb(heap, heap->size - 1, value);
    return STATUS_OK;
}
```

From [binary_heap.c](src/binary_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(1). */
Status get_first(const BinaryHeap *heap, const void **value) {
    if (heap->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->arr[0];
    return STATUS_OK;
}
```

From [binary_heap.c](src/binary_heap.c).

### `remove_first`

```c
/** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n). */
Status remove_first(BinaryHeap *heap, const void **value) {
    if (heap->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->arr[0];
    heap->size--;
    if (heap->size > 0) {
        sink(heap, 0, heap->arr[heap->size]);
    }
    return STATUS_OK;
}
```

From [binary_heap.c](src/binary_heap.c).

### The functions they use

```c
/** The heap's operations, with climbing and sinking written recursively. */
#include "binary_heap.h"

#include <stdlib.h>

void create(BinaryHeap *heap, CompareFn compare) {
    heap->arr = NULL;
    heap->capacity = heap->size = 0;
    heap->compare = compare;
}
```

```c
/** Finds the place for a value that starts at the given place, on the way up. */
static void climb(BinaryHeap *heap, int place, const void *value) {
    int above = (place - 1) / 2;
    if (place == 0 || !smaller(heap, value, heap->arr[above])) {
        heap->arr[place] = value;               /* base case: nothing larger is above it */
    } else {
        heap->arr[place] = heap->arr[above];
        climb(heap, above, value);
    }
}
```

```c
/** Finds the place for a value that starts at the given place, on the way down. */
static void sink(BinaryHeap *heap, int place, const void *value) {
    int below = 2 * place + 1;
    if (below + 1 < heap->size && smaller(heap, heap->arr[below + 1], heap->arr[below])) {
        below++;                                /* the smaller of the two below */
    }
    if (below >= heap->size || !smaller(heap, heap->arr[below], value)) {
        heap->arr[place] = value;               /* base case: nothing smaller is below it */
    } else {
        heap->arr[place] = heap->arr[below];
        sink(heap, below, value);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [binary_heap.c](src/binary_heap.c) | The heap's operations, with climbing and sinking written recursively. |
| [binary_heap.h](src/binary_heap.h) | A binary heap: the smallest element is always at the front, and nothing else is promised. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a hospital's emergency department, where the most urgent patient is always seen first. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binary_heap.c](tests/test_binary_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [01-binary-heap-v1](../01-binary-heap-v1) | with loops, for one type of element |
| [01-binary-heap-v2](../01-binary-heap-v2) | recursively, for one type of element |
| [01-binary-heap-v3](../01-binary-heap-v3) | with loops, for any type of element |
| **01-binary-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Quadtree](../../trees/16-quadtree-v1) · Next: [d-ary Heap](../../heaps/02-d-ary-heap-v1) · [All projects](../../index.md)
