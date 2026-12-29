# d-ary Heap in C

**The same emergency department with four patients below each one instead of two: fewer rows, and a shorter climb.**

![d-ary Heap](docs/images/structure.svg)

A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.

The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the ones below it are at d x i + 1 up to d x i + d.

With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a shorter way too, but has to be compared with all the d below it in each row. Climbing and sinking are written recursively, one call for each row.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

The same triage, with fewer levels to climb. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A long way up | in a binary heap two patients are below each one, so a million patients make 20 rows |
| Four below each, instead of two | nobody is more urgent than the one above, as before, but now four are below each |
| Somebody very urgent | a 1 comes in at the end and climbs: 2 moves, 2 comparisons |
| The first is called in | 1 leaves, and the last one takes the empty place and sinks |
| How many ways are best? | 1,000 patients in a mixed order: |
| Any element with an order | a heap of structs, ordered by urgency: Ben 2, then Cat 4, then Ann 6 |
| Good days and bad days | four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves |

- **[The story, step by step](docs/d-ary-heap-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `remove_first` | Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d). |

The demo measures it, and prints:

```text
four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves
and each called in: best 0, average 4.0, worst 5 moves
first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst
remove_first: O(d x log n / log d), since d patients are compared in each row
space: O(n), one array and no pointers
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `create_from`

```c
/** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
Status create_from(DAryHeap *heap, int ways, const void *const *values, int n, CompareFn compare) {
    create(heap, ways, compare);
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
    for (int place = (n - 2 + ways) / ways - 1; place >= 0; place--) {
        sink(heap, place, heap->arr[place]);
    }
    return STATUS_OK;
}
```

From [d_ary_heap.c](src/d_ary_heap.c).

### `insert`

```c
/** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
Status insert(DAryHeap *heap, const void *value) {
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

From [d_ary_heap.c](src/d_ary_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(1). */
Status get_first(const DAryHeap *heap, const void **value) {
    if (heap->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->arr[0];
    return STATUS_OK;
}
```

From [d_ary_heap.c](src/d_ary_heap.c).

### `remove_first`

```c
/** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d). */
Status remove_first(DAryHeap *heap, const void **value) {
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

From [d_ary_heap.c](src/d_ary_heap.c).

### The functions they use

```c
/** The heap's operations, with climbing and sinking written recursively. */
#include "d_ary_heap.h"

#include <stdlib.h>

void create(DAryHeap *heap, int ways, CompareFn compare) {
    heap->arr = NULL;
    heap->capacity = heap->size = 0;
    heap->ways = ways;
    heap->compare = compare;
}
```

```c
/** The place of the smallest element just below a place, or -1 when nothing is below it. */
static int smallest_below(const DAryHeap *heap, int place) {
    int first = heap->ways * place + 1;
    int smallest = first;
    for (int next = first + 1; next < first + heap->ways && next < heap->size; next++) {
        smallest = smaller(heap, heap->arr[next], heap->arr[smallest]) ? next : smallest;
    }
    return first < heap->size ? smallest : -1;
}
```

```c
/** Finds the place for a value that starts at the given place, on the way up. */
static void climb(DAryHeap *heap, int place, const void *value) {
    int above = (place - 1) / heap->ways;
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
static void sink(DAryHeap *heap, int place, const void *value) {
    int below = smallest_below(heap, place);
    if (below < 0 || !smaller(heap, heap->arr[below], value)) {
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
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [d_ary_heap.c](src/d_ary_heap.c) | The heap's operations, with climbing and sinking written recursively. |
| [d_ary_heap.h](src/d_ary_heap.h) | A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two. |
| [demo.c](src/demo.c) | Follows a big emergency department, where a heap with more ways down has fewer rows to climb. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_d_ary_heap.c](tests/test_d_ary_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-d-ary-heap-v1](../02-d-ary-heap-v1) | with loops, for one type of element |
| [02-d-ary-heap-v2](../02-d-ary-heap-v2) | recursively, for one type of element |
| [02-d-ary-heap-v3](../02-d-ary-heap-v3) | with loops, for any type of element |
| **02-d-ary-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binary Heap](../../heaps/01-binary-heap-v1) · Next: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · [All projects](../../index.md)
