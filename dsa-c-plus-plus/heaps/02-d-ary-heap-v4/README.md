# d-ary Heap in C++

**The same emergency department with four patients below each one instead of two: fewer rows, and a shorter climb.**

![d-ary Heap](docs/images/structure.svg)

A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.

The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the ones below it are at d x i + 1 up to d x i + d.

With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a shorter way too, but has to be compared with all the d below it in each row. Climbing and sinking are written recursively, one call for each row.

The element type needs <, and a default value, because new E[n] fills every place.

## The example

The same triage, with fewer levels to climb. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A long way up | in a binary heap two patients are below each one, so a million patients make 20 rows |
| Four below each, instead of two | nobody is more urgent than the one above, as before, but now four are below each |
| Somebody very urgent | a 1 comes in at the end and climbs: 2 moves, 2 comparisons |
| The first is called in | 1 leaves, and the last one takes the empty place and sinks |
| How many ways are best? | 1,000 patients in a mixed order: |
| Any element with an order | DAryHeap&lt;Patient>, ordered by urgency: Ben 2, then Cat 4, then Ann 6 |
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
| `DAryHeap` | A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). |
| `insert` | Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. |
| `first` | The smallest element, which stays in the heap. O(1). |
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

### `DAryHeap`

```cpp
/** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
DAryHeap(int ways, const E *values, int n)
    : d(checked(ways)), arr(new E[n > 8 ? n : 8]), capacity(n > 8 ? n : 8), count(n) {
    for (int i = 0; i < n; i++) {
        arr[i] = values[i];
    }
    for (int place = (n - 2 + d) / d - 1; place >= 0; place--) {
        sink(place, E(arr[place]));
    }
}
```

From [d_ary_heap.hpp](src/d_ary_heap.hpp).

### `insert`

```cpp
/** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
void insert(const E &value) {
    E fresh = value;                       /* a copy: value may lie in the array that is about to be replaced */
    if (count == capacity) {
        E *bigger = new E[2 * capacity];
        for (int i = 0; i < count; i++) {
            bigger[i] = arr[i];
        }
        delete[] arr;
        arr = bigger;
        capacity *= 2;
    }
    count++;
    climb(count - 1, fresh);
}
```

From [d_ary_heap.hpp](src/d_ary_heap.hpp).

### `first`

```cpp
/** The smallest element, which stays in the heap. O(1). */
const E &first() const {
    if (count == 0) {
        throw std::underflow_error("underflow: the heap is empty");
    }
    return arr[0];
}
```

From [d_ary_heap.hpp](src/d_ary_heap.hpp).

### `remove_first`

```cpp
/** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d). */
E remove_first() {
    E smallest = first();
    count--;
    if (count > 0) {
        sink(0, E(arr[count]));
    }
    return smallest;
}
```

From [d_ary_heap.hpp](src/d_ary_heap.hpp).

### The functions they use

```cpp
/** The place of the smallest element just below a place, or -1 when nothing is below it. */
int smallest_below(int place) const {
    int first = d * place + 1;
    int smallest = first;
    for (int next = first + 1; next < first + d && next < count; next++) {
        smallest = arr[next] < arr[smallest] ? next : smallest;
    }
    return first < count ? smallest : -1;
}
```

```cpp
/** Finds the place for a value that starts at the given place, on the way up. */
void climb(int place, const E &value) {
    int above = (place - 1) / d;
    if (place == 0 || !(value < arr[above])) {
        arr[place] = value;                 /* base case: nothing larger is above it */
    } else {
        arr[place] = arr[above];
        climb(above, value);
    }
}
```

```cpp
/** Finds the place for a value that starts at the given place, on the way down. */
void sink(int place, const E &value) {
    int below = smallest_below(place);
    if (below < 0 || !(arr[below] < value)) {
        arr[place] = value;                 /* base case: nothing smaller is below it */
    } else {
        arr[place] = arr[below];
        sink(below, value);
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [d_ary_heap.hpp](src/d_ary_heap.hpp) | A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two. |
| [demo.cpp](src/demo.cpp) | Follows a big emergency department, where a heap with more ways down has fewer rows to climb. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_d_ary_heap.cpp](tests/test_d_ary_heap.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-d-ary-heap-v1](../02-d-ary-heap-v1) | with loops, for one type of element |
| [02-d-ary-heap-v2](../02-d-ary-heap-v2) | recursively, for one type of element |
| [02-d-ary-heap-v3](../02-d-ary-heap-v3) | with loops, for any type of element |
| **02-d-ary-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binary Heap](../../heaps/01-binary-heap-v1) · Next: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · [All projects](../../index.md)
