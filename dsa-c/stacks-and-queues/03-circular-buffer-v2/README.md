# Circular Buffer in C

**A dash camera keeps only the newest clips: when the memory card is full, the oldest clip is written over.**

![Circular Buffer](docs/images/structure.svg)

A circular buffer of any type: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one.

head is the index of the oldest element and size says how many are in use. The element i places after the oldest is in place (head + i) % capacity: the remainder turns the place after the last one into place 0. Nothing is shifted and the array never grows, so writing and reading are O(1).

The array is a block of bytes and every element is elem_size bytes, as qsort sees an array. Elements are copied in and out with memcpy, so the buffer owns its copies: right for a camera, whose next picture overwrites the last one in the caller's memory.

## The example

A dashcam that keeps only the last minute of footage. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A memory card that fills up | one clip a second is 3600 clips an hour, and nearly all are never watched |
| Joining the end to the beginning | five clips in five places: \| 8:01@41 \| 8:02@42 \| 8:03@43 \| 8:04@44 \| 8:05@45 \| |
| One more clip than there is room for | writing 8:06@46 replaces 8:01@41: 1 write, 0 shifts |
| A bump in the road | what happened just before? get 4 gives 8:07@47 |
| Saving the clips | reading takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47 |
| One buffer, any type | elem_size 12 for clips, 4 for speeds; the last three speeds: [50, 51, 52] |
| Good days and bad days | write, read and get: 1 step in the best, average and worst case, empty or full |

- **[The story, step by step](docs/circular-buffer-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `write_element` | Write: stores the element after the newest, replacing the oldest when full. O(1) in every case. |
| `read_element` | Read: takes the oldest element out. O(1) in every case. |
| `get` | The element i places after the oldest, left where it is. O(1): the index is computed. |
| `display` | Display: the elements from the oldest to the newest. O(n). |

The demo measures it, and prints:

```text
write, read and get: 1 step in the best, average and worst case, empty or full
space: the places it began with, O(capacity), however much is written
```

## The operations in code

### `write_element`

```c
/** Write: stores the element after the newest, replacing the oldest when full. O(1) in every case. */
Status write_element(CircularBuffer *b, const void *value) {
    int tail = (b->head + b->size) % b->capacity;
    memcpy(place(b, tail), value, b->elem_size);
    if (is_full(b)) {
        b->head = (b->head + 1) % b->capacity;      /* the second oldest is now the oldest */
        return STATUS_REPLACED;
    }
    b->size++;
    return STATUS_OK;
}
```

From [circular_buffer.c](src/circular_buffer.c).

### `read_element`

```c
/** Read: takes the oldest element out. O(1) in every case. */
Status read_element(CircularBuffer *b, void *value) {
    if (is_empty(b)) {
        return STATUS_UNDERFLOW;
    }
    get(b, 0, value);
    b->head = (b->head + 1) % b->capacity;
    b->size--;
    return STATUS_OK;
}
```

From [circular_buffer.c](src/circular_buffer.c).

### `get`

```c
/** The element i places after the oldest, left where it is. O(1): the index is computed. */
Status get(const CircularBuffer *b, int i, void *value) {
    if (i < 0 || i >= b->size) {
        return STATUS_OUT_OF_RANGE;
    }
    int index = (b->head + i) % b->capacity;
    memcpy(value, place(b, index), b->elem_size);
    return STATUS_OK;
}
```

From [circular_buffer.c](src/circular_buffer.c).

### `display`

```c
/** Display: the elements from the oldest to the newest. O(n). */
void display(const CircularBuffer *b, PrintFn print) {
    printf("[");
    for (int i = 0; i < b->size; i++) {
        int index = (b->head + i) % b->capacity;
        printf("%s", i > 0 ? ", " : "");
        print(place(b, index));
    }
    printf("]");
}
```

From [circular_buffer.c](src/circular_buffer.c).

### The functions they use

```c
/** The circular buffer's operations: every index is taken modulo the capacity. */
#include "circular_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** The address of the place at an index of the array. */
static unsigned char *place(const CircularBuffer *b, int index) {
    return b->data + (size_t) index * b->elem_size;
}
```

```c
/** The array as it lies in memory, "-" for a place not in use. */
void display_places(const CircularBuffer *b, PrintFn print) {
    printf("|");
    for (int i = 0; i < b->capacity; i++) {
        printf(" ");
        if ((i - b->head + b->capacity) % b->capacity < b->size) {
            print(place(b, i));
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
| [circular_buffer.c](src/circular_buffer.c) | The circular buffer's operations: every index is taken modulo the capacity. |
| [circular_buffer.h](src/circular_buffer.h) | A circular buffer of any type: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one. |
| [demo.c](src/demo.c) | Follows a dashcam that keeps only its last few clips, up to the moment they are needed. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_circular_buffer.c](tests/test_circular_buffer.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-buffer-v1](../03-circular-buffer-v1) | with loops, for one type of element |
| **03-circular-buffer-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Queue](../../stacks-and-queues/02-queue-v1) · Next: [Deque](../../stacks-and-queues/04-deque-v1) · [All projects](../../index.md)
