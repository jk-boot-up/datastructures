# Deque in C++

**A doctor's waiting room where an urgent patient may join at the front: a line with two open ends.**

![Deque](docs/images/structure.svg)

A deque (double-ended queue) of strings: elements join and leave at both ends.

The elements sit in a circular array: head is the index of the first one, and position i is arr[(head + i) % capacity]. Inserting at the front steps head back one place, wrapping from index 0 to the last index, so nothing is shifted at either end. A full array is replaced by one twice as big: that insert is O(n), but it is rare, so an insert is O(1) amortised.

## The example

A hospital waiting room where urgent cases join at the front. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Someone urgent arrives | waiting: Ann, Ben, Cara; then Dev arrives and cannot wait |
| A line with two open ends | three join at the rear: \| Ann \| Ben \| Cara \| - \|, front at index 0 |
| The room is full | Eve needs a fifth place: 4 copies into an array of 8 |
| Seen, and gone home | delete_front() = Dev: the doctor calls the next patient |
| A stack and a queue in one | insert_rear with delete_rear is a stack: 1, 2, 3 go in and 3 comes out |
| Good days and bad days | 1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies |

- **[The story, step by step](docs/deque-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert_front` | Insertion at the front: step head back one place and write there. O(1) amortised, O(n) worst case. |
| `insert_rear` | Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. |
| `delete_front` | Deletion at the front: head moves on one place. O(1) in every case. |
| `delete_rear` | Deletion at the rear: there is one element fewer. O(1) in every case. |
| `front` | The element at the front, left where it is. O(1). |
| `rear` | The element at the rear, left where it is. O(1). |
| `display` | Display: every element from the front to the rear. O(n). |
| `grow_if_full` | Replaces a full array with one twice as big, copying the elements in order from index 0. O(n). |

The demo measures it, and prints:

```text
1,024 inserts at both ends, from room for 1: best 1, average 2.0, worst 513 writes and copies
delete, front and rear: 1 step in the best, average and worst case
space: O(n), with at most about half of the places empty while it only grows
```

## The operations in code

### `insert_front`

```cpp
/** Insertion at the front: step head back one place and write there. O(1) amortised, O(n) worst case. */
void insert_front(const std::string &value) {
    grow_if_full();
    head = (head - 1 + max) % max;      /* + max: the % of a negative number is negative */
    arr[head] = value;
    count++;
}
```

From [deque.hpp](src/deque.hpp).

### `insert_rear`

```cpp
/** Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. */
void insert_rear(const std::string &value) {
    grow_if_full();
    arr[(head + count) % max] = value;
    count++;
}
```

From [deque.hpp](src/deque.hpp).

### `delete_front`

```cpp
/** Deletion at the front: head moves on one place. O(1) in every case. */
std::string delete_front() {
    std::string value = front();
    head = (head + 1) % max;
    count--;
    return value;
}
```

From [deque.hpp](src/deque.hpp).

### `delete_rear`

```cpp
/** Deletion at the rear: there is one element fewer. O(1) in every case. */
std::string delete_rear() {
    std::string value = rear();
    count--;
    return value;
}
```

From [deque.hpp](src/deque.hpp).

### `front`

```cpp
/** The element at the front, left where it is. O(1). */
const std::string &front() const {
    check_not_empty();
    return arr[head];
}
```

From [deque.hpp](src/deque.hpp).

### `rear`

```cpp
/** The element at the rear, left where it is. O(1). */
const std::string &rear() const {
    check_not_empty();
    return arr[(head + count - 1) % max];
}
```

From [deque.hpp](src/deque.hpp).

### The functions they use

```cpp
/** The array as it lies in memory, "-" for a place not in use. */
void display_places(std::ostream &out) const {
    out << '|';
    for (int i = 0; i < max; i++) {
        if ((i - head + max) % max < count) {
            out << ' ' << arr[i] << " |";
        } else {
            out << " - |";
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a hospital waiting room through an evening: most people join at the back, urgent cases at the front. |
| [deque.hpp](src/deque.hpp) | A deque (double-ended queue) of strings: elements join and leave at both ends. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_deque.cpp](tests/test_deque.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **04-deque-v1** | with loops, for one type of element (this project) |
| [04-deque-v2](../04-deque-v2) | with loops, for any type of element |

---

Stacks and queues. Before this: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · Next: [Hash Table with Separate Chaining](../../hashing/01-hash-table-separate-chaining-v1) · [All projects](../../index.md)
