# Indexed Priority Queue in C

**An airport board: the next flight is always in front, and a delayed flight is found at once and moved.**

![Indexed Priority Queue](docs/images/structure.svg)

An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.

The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the front. A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both are changed. So an item is found in one step, and after a change it only has to climb or sink.

The queue stores the addresses of the priorities, which the caller keeps, and orders them with the caller's comparison function.

## The example

An airport board where a flight's delay changes its place. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A board that keeps changing | an airport wants to know which flight leaves next, and a heap has that one always at the front |
| Every flight knows its place | the heap, row by row: Rome 9:05 / Lima 9:10, Delhi 9:20 / Oslo 9:30, Paris 9:40, Cairo 9:50 |
| A flight is delayed | Rome is now at 9:45; it is found at place 0 in one step, and sinks: 2 moves |
| A flight is brought forward | Cairo is now at 9:00; it is found at place 5, and climbs: 2 moves |
| A flight is cancelled | Oslo is taken out of place 1, and the last flight in the heap, Delhi, goes there |
| One after another they leave | Cairo 9:00, Lima 9:10, Delhi 9:20, Paris 9:40, Rome 9:45 |
| Any priority with an order | structs with a day and an hour: Cairo was first, and is moved to day 3 at 6 |
| Good days and bad days | 1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves |

- **[The story, step by step](docs/indexed-priority-queue-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `create` | An empty queue for the items 0 to items - 1. O(items). |
| `insert` | Insertion: at the end, and then up. Average O(1), worst O(log n). |
| `change` | Gives an item a new priority, smaller or larger. O(log n). |
| `get_first` | The item with the smallest priority, which stays in the queue. O(1). |
| `remove_first` | Takes the item with the smallest priority out. O(log n). |
| `remove_item` | Takes any item out: the last one goes to its place, and then up or down. O(log n). |

The demo measures it, and prints:

```text
1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves
first, contains and an item's place: O(1); insert: O(1) on average, O(log n) at worst
change, remove_item and remove_first: O(log n) at worst
in a plain heap, a change is O(n), because the flight has to be looked for
space: O(n), three arrays with one place for each flight
```

## The operations in code

### `create`

```c
/** An empty queue for the items 0 to items - 1. O(items). */
Status create(IndexedPriorityQueue *queue, int items, CompareFn compare) {
    queue->items = items;
    queue->size = 0;
    queue->heap = malloc((size_t) items * sizeof *queue->heap);
    queue->places = malloc((size_t) items * sizeof *queue->places);
    queue->priorities = malloc((size_t) items * sizeof *queue->priorities);
    queue->compare = compare;
    if (queue->heap == NULL || queue->places == NULL || queue->priorities == NULL) {
        destroy(queue);
        return STATUS_NO_MEMORY;
    }
    for (int item = 0; item < items; item++) {
        queue->places[item] = NOT_IN;
    }
    return STATUS_OK;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### `insert`

```c
/** Insertion: at the end, and then up. Average O(1), worst O(log n). */
Status insert(IndexedPriorityQueue *queue, int item, const void *priority) {
    if (item < 0 || item >= queue->items) {
        return STATUS_NO_SUCH_ITEM;
    }
    if (contains(queue, item)) {
        return STATUS_ALREADY_IN;
    }
    queue->priorities[item] = priority;
    set(queue, queue->size, item);
    queue->size++;
    climb(queue, item);
    return STATUS_OK;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### `change`

```c
/** Gives an item a new priority, smaller or larger. O(log n). */
Status change(IndexedPriorityQueue *queue, int item, const void *priority) {
    if (!contains(queue, item)) {
        return STATUS_NOT_FOUND;
    }
    queue->priorities[item] = priority;
    climb(queue, item);                         /* only one of the two does anything */
    sink(queue, item);
    return STATUS_OK;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### `get_first`

```c
/** The item with the smallest priority, which stays in the queue. O(1). */
Status get_first(const IndexedPriorityQueue *queue, int *item) {
    if (queue->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *item = queue->heap[0];
    return STATUS_OK;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### `remove_first`

```c
/** Takes the item with the smallest priority out. O(log n). */
Status remove_first(IndexedPriorityQueue *queue, int *item) {
    Status status = get_first(queue, item);
    return status == STATUS_OK ? remove_item(queue, *item) : status;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### `remove_item`

```c
/** Takes any item out: the last one goes to its place, and then up or down. O(log n). */
Status remove_item(IndexedPriorityQueue *queue, int item) {
    if (!contains(queue, item)) {
        return STATUS_NOT_FOUND;
    }
    queue->size--;
    int last = queue->heap[queue->size];
    set(queue, queue->places[item], last);
    queue->places[item] = NOT_IN;
    if (last != item) {
        climb(queue, last);
        sink(queue, last);
    }
    return STATUS_OK;
}
```

From [indexed_priority_queue.c](src/indexed_priority_queue.c).

### The functions they use

```c
/** The queue's operations. The heap and the array of places are only ever changed together, by set. */
#include "indexed_priority_queue.h"

#include <stdlib.h>

/** An empty queue for the items 0 to items - 1. O(items). */
Status create(IndexedPriorityQueue *queue, int items, CompareFn compare) {
    queue->items = items;
    queue->size = 0;
    queue->heap = malloc((size_t) items * sizeof *queue->heap);
    queue->places = malloc((size_t) items * sizeof *queue->places);
    queue->priorities = malloc((size_t) items * sizeof *queue->priorities);
    queue->compare = compare;
    if (queue->heap == NULL || queue->places == NULL || queue->priorities == NULL) {
        destroy(queue);
        return STATUS_NO_MEMORY;
    }
    for (int item = 0; item < items; item++) {
        queue->places[item] = NOT_IN;
    }
    return STATUS_OK;
}
```

```c
/**
 * An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.
 *
 * The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the front.
 * A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both are
 * changed. So an item is found in one step, and after a change it only has to climb or sink.
 *
 * The queue stores the addresses of the priorities, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef INDEXED_PRIORITY_QUEUE_H
#define INDEXED_PRIORITY_QUEUE_H

#define NOT_IN (-1)

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_SUCH_ITEM,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the board of an airport, where the next flight to leave is on top and every delay changes the order. |
| [indexed_priority_queue.c](src/indexed_priority_queue.c) | The queue's operations. |
| [indexed_priority_queue.h](src/indexed_priority_queue.h) | An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_indexed_priority_queue.c](tests/test_indexed_priority_queue.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-indexed-priority-queue-v1](../03-indexed-priority-queue-v1) | with loops, for one type of element |
| **03-indexed-priority-queue-v2** | with loops, for any type of element (this project) |

---

Heaps and priority queues. Before this: [d-ary Heap](../../heaps/02-d-ary-heap-v1) · Next: [Leftist Heap](../../heaps/04-leftist-heap-v1) · [All projects](../../index.md)
