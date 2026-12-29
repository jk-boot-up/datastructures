# Queue in C++

**Documents wait for a printer: the first one in is the first one out, and nobody else has to move.**

![Queue](docs/images/structure.svg)

A queue of any type on a linked list: elements join at the rear and leave from the front.

front is the node that leaves next and rear is the node that joined last. Enqueue links a new node after rear; dequeue moves front on to the next node. Neither walks along the line, so both take one step whatever the length. The first element in is the first out (FIFO).

## The example

Documents waiting at an office printer. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A line where everyone keeps moving up | 1,000 documents in an array, and the first one prints: 999 shifts |
| Documents joining at the rear | after three enqueues: front -> report (12p) -> poster (1p) -> invoice (2p) <- rear |
| Printing from the front | dequeue() = report (12p): one pointer moves, and nobody shifts |
| How long until mine? | search(ticket): 2 ahead of it |
| The last document prints | dequeue() = poster (1p) |
| One queue, any type | Queue&lt;int> for the ticket machine: front -> 41 -> 42 -> 43 <- rear |
| Good days and bad days | enqueue and dequeue: 1 step in the best, average and worst case |

- **[The story, step by step](docs/queue-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `enqueue` | Enqueue: a new node joins after rear and becomes rear. O(1) in every case. |
| `dequeue` | Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. |
| `front` | The element that leaves next, left where it is. O(1). |
| `rear` | The element that joined last, left where it is. O(1). |
| `search` | Search: how many are ahead of the first match, or -1. Best O(1), average and worst O(n). |
| `display` | Display: every element from the front to the rear. O(n). |

The demo measures it, and prints:

```text
enqueue and dequeue: 1 step in the best, average and worst case
search among 1,000: best 1, average 500.5, worst 1000 nodes visited
space: one node for each document waiting, O(n), and nothing kept in reserve
```

## The operations in code

### `enqueue`

```cpp
/** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
void enqueue(const T &value) {
    Node *node = new Node{value, nullptr};
    if (rear_node == nullptr) {
        front_node = node;          /* the first in an empty queue is both front and rear */
    } else {
        rear_node->next = node;
    }
    rear_node = node;
    count++;
}
```

From [queue.hpp](src/queue.hpp).

### `dequeue`

```cpp
/** Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. */
T dequeue() {
    check_not_empty();
    Node *old = front_node;
    T value = old->data;
    front_node = old->next;
    if (front_node == nullptr) {
        rear_node = nullptr;        /* rear must not point at a deleted node */
    }
    delete old;
    count--;
    return value;
}
```

From [queue.hpp](src/queue.hpp).

### `front`

```cpp
/** The element that leaves next, left where it is. O(1). */
const T &front() const {
    check_not_empty();
    return front_node->data;
}
```

From [queue.hpp](src/queue.hpp).

### `rear`

```cpp
/** The element that joined last, left where it is. O(1). */
const T &rear() const {
    check_not_empty();
    return rear_node->data;
}
```

From [queue.hpp](src/queue.hpp).

### `search`

```cpp
/** Search: how many are ahead of the first match, or -1. Best O(1), average and worst O(n). */
int search(const T &key) const {
    int ahead = 0;
    for (const Node *node = front_node; node != nullptr; node = node->next) {
        if (node->data == key) {
            return ahead;
        }
        ahead++;
    }
    return -1;
}
```

From [queue.hpp](src/queue.hpp).

### `display`

```cpp
/** Display: every element from the front to the rear. O(n). */
void display(std::ostream &out) const {
    out << "front";
    for (const Node *node = front_node; node != nullptr; node = node->next) {
        out << " -> " << node->data;
    }
    out << (is_empty() ? " and rear: empty" : " <- rear");
}
```

From [queue.hpp](src/queue.hpp).

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows an office printer through a morning: documents arrive, wait their turn, and print. |
| [queue.hpp](src/queue.hpp) | A queue of any type on a linked list: elements join at the rear and leave from the front. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_queue.cpp](tests/test_queue.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [02-queue-v1](../02-queue-v1) | with loops, for one type of element |
| **02-queue-v2** | with loops, for any type of element (this project) |

---

Stacks and queues. Before this: [Stack](../../stacks-and-queues/01-stack-v1) · Next: [Circular Buffer](../../stacks-and-queues/03-circular-buffer-v1) · [All projects](../../index.md)
