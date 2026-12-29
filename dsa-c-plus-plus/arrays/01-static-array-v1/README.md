# Static Array in C++

**A week of temperatures in one block of memory: any day is reached in one step, but the block never grows.**

![Static Array](docs/images/structure.svg)

A static (fixed-capacity) array of integers: n elements in arr[0] to arr[n - 1], in one block of memory.

Reaching arr[i] is one step, because its address is computed: base + i x element size. Inserting or deleting in the middle shifts the elements after it. The capacity never changes.

## The example

A week of daily temperatures, one numbered slot per day. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A week in seven variables | mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20 |
| The same week in one array | [21, 23, 19, 25, 24, 22, 20] |
| Which day was the hottest? | find_max() = index 3, 25 C, after 6 comparisons |
| Which day was 24 degrees? | linear search: index 4 after 5 comparisons |
| A reading left out, and a reading that was wrong | insert_at(2) shifts 5 |
| No room left | insert_at with 10 of 10 in use: overflow: the array is full |
| Good days and bad days | linear search: best 1, average 4.0, worst 7 comparisons |

- **[The story, step by step](docs/static-array-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `get` | Access: the element at index i. O(1) in every case. |
| `update` | Update: replaces the element at index i. O(1) in every case. |
| `insert_at` | Insertion at pos (0 to n): shifts the elements from pos onwards right. Best O(1), average and worst O(n). |
| `delete_at` | Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). |
| `linear_search` | Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). |
| `binary_search` | Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). |
| `find_max` | The index of the largest element (the first, on a tie), or -1 when empty. O(n). |
| `sum` | The sum of the elements. O(n). |
| `reverse` | Reverses the elements in place, swapping from the ends inward. O(n). |
| `traverse` | Traversal: every element in order. O(n). |

The demo measures it, and prints:

```text
linear search: best 1, average 4.0, worst 7 comparisons
binary search: best 1, average 2.4, worst 3 comparisons
insert: best 0, average 3.5, worst 7 shifts
delete: best 0, average 3.0, worst 6 shifts
extra space: O(1); the array itself is O(capacity)
```

## The operations in code

### `get`

```cpp
/** Access: the element at index i. O(1) in every case. */
const int &get(int i) const {
    check_index(i);
    return arr[i];
}
```

From [static_array.hpp](src/static_array.hpp).

### `update`

```cpp
/** Update: replaces the element at index i. O(1) in every case. */
void update(int i, const int &value) {
    check_index(i);
    arr[i] = value;
}
```

From [static_array.hpp](src/static_array.hpp).

### `insert_at`

```cpp
/** Insertion at pos (0 to n): shifts the elements from pos onwards right. Best O(1), average and worst O(n). */
void insert_at(int pos, const int &value) {
    if (is_full()) {
        throw std::overflow_error("overflow: the array is full");
    }
    if (pos < 0 || pos > n) {
        throw std::out_of_range("no such position");
    }
    for (int i = n - 1; i >= pos; i--) {
        arr[i + 1] = arr[i];
    }
    arr[pos] = value;
    n++;
}
```

From [static_array.hpp](src/static_array.hpp).

### `delete_at`

```cpp
/** Deletion at pos: shifts the elements after pos left. Best O(1), average and worst O(n). */
int delete_at(int pos) {
    if (n == 0) {
        throw std::underflow_error("underflow: the array is empty");
    }
    check_index(pos);
    int deleted = arr[pos];
    for (int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    n--;
    return deleted;
}
```

From [static_array.hpp](src/static_array.hpp).

### `linear_search`

```cpp
/** Linear search: the first index holding key, or -1. Best O(1), average and worst O(n). */
int linear_search(const int &key) const {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}
```

From [static_array.hpp](src/static_array.hpp).

### `binary_search`

```cpp
/** Binary search in a sorted array: discard half each time. Best O(1), average and worst O(log n). */
int binary_search(const int &key) const {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;       /* not (low + high) / 2, which can overflow */
        if (arr[mid] == key) {
            return mid;
        }
        if (arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
```

From [static_array.hpp](src/static_array.hpp).

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a weather station's week of temperatures: read, searched, corrected, and grown out of. |
| [static_array.hpp](src/static_array.hpp) | A static (fixed-capacity) array of integers: n elements in arr[0] to arr[n - 1], in one block of memory. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_static_array.cpp](tests/test_static_array.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **01-static-array-v1** | with loops, for one type of element (this project) |
| [01-static-array-v2](../01-static-array-v2) | recursively, for one type of element |
| [01-static-array-v3](../01-static-array-v3) | with loops, for any type of element |
| [01-static-array-v4](../01-static-array-v4) | recursively, for any type of element |

---

Arrays. Next: [Dynamic Array](../../arrays/02-dynamic-array-v1) · [All projects](../../index.md)
