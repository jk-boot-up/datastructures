# Circular Buffer in C++

**A dash camera keeps only the newest clips: when the memory card is full, the oldest clip is written over.**

![Circular Buffer](docs/images/structure.svg)

A circular buffer of any type: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one.

head is the index of the oldest element and count says how many are in use. The element i places after the oldest is in arr[(head + i) % capacity]: the remainder turns the place after the last one into place 0. Nothing is shifted and the array never grows, so writing and reading are always O(1).

## The example

A dashcam that keeps only the last minute of footage. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A memory card that fills up | one clip a second is 3600 clips an hour, and nearly all are never watched |
| Joining the end to the beginning | five clips in five places: \| 8:01@41 \| 8:02@42 \| 8:03@43 \| 8:04@44 \| 8:05@45 \| |
| One more clip than there is room for | write(8:06@46) replaces 8:01@41: 1 write, 0 shifts |
| A bump in the road | what happened just before? get(4) = 8:07@47 |
| Saving the clips | read() takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47 |
| One buffer, any type | CircularBuffer&lt;int> keeps the last three speeds: [50, 51, 52] |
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
| `write` | Write: stores the element after the newest one, replacing the oldest when the buffer is full. O(1) in every case. Returns true if an element was replaced. |
| `read` | Read: takes the oldest element out. O(1) in every case. |
| `get` | The element i places after the oldest, left where it is. O(1): the index is computed. |
| `display` | Display: the elements from the oldest to the newest. O(n). |

The demo measures it, and prints:

```text
write, read and get: 1 step in the best, average and worst case, empty or full
space: the places it began with, O(capacity), however much is written
```

## The operations in code

### `write`

```cpp
/**
 * Write: stores the element after the newest one, replacing the oldest when the buffer is full.
 * O(1) in every case. Returns true if an element was replaced.
 */
bool write(const T &value) {
    arr[tail_index()] = value;
    if (is_full()) {
        head = (head + 1) % max;        /* the second oldest is now the oldest */
        return true;
    }
    count++;
    return false;
}
```

From [circular_buffer.hpp](src/circular_buffer.hpp).

### `read`

```cpp
/** Read: takes the oldest element out. O(1) in every case. */
T read() {
    if (is_empty()) {
        throw std::underflow_error("underflow: the buffer is empty");
    }
    T value = arr[head];
    head = (head + 1) % max;
    count--;
    return value;
}
```

From [circular_buffer.hpp](src/circular_buffer.hpp).

### `get`

```cpp
/** The element i places after the oldest, left where it is. O(1): the index is computed. */
const T &get(int i) const {
    if (i < 0 || i >= count) {
        throw std::out_of_range("no element at that position");
    }
    return arr[(head + i) % max];
}
```

From [circular_buffer.hpp](src/circular_buffer.hpp).

### `display`

```cpp
/** Display: the elements from the oldest to the newest. O(n). */
void display(std::ostream &out) const {
    out << '[';
    for (int i = 0; i < count; i++) {
        out << (i > 0 ? ", " : "") << get(i);
    }
    out << ']';
}
```

From [circular_buffer.hpp](src/circular_buffer.hpp).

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
| [circular_buffer.hpp](src/circular_buffer.hpp) | A circular buffer of any type: a fixed array whose end joins back to its beginning, so when it is full each new element replaces the oldest one. |
| [demo.cpp](src/demo.cpp) | Follows a dashcam that keeps only its last few clips, up to the moment they are needed. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_circular_buffer.cpp](tests/test_circular_buffer.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [03-circular-buffer-v1](../03-circular-buffer-v1) | with loops, for one type of element |
| **03-circular-buffer-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Queue](../../stacks-and-queues/02-queue-v1) · Next: [Deque](../../stacks-and-queues/04-deque-v1) · [All projects](../../index.md)
