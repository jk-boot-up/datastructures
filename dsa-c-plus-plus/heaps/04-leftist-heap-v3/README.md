# Leftist Heap in C++

**Two hospitals merge their waiting lists: only two short sides are walked, and the rest is not touched.**

![Leftist Heap](docs/images/structure.svg)

A leftist heap: a heap of nodes with pointers, made for merging.

No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.

Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge: a new element is a heap of one, and when the first is taken, the two parts below it are merged. Merging is written with a loop that goes down and one that comes back up.

The element type needs only <.

## The example

Merging two hospitals' waiting lists. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One of two hospitals closes | two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes |
| A heap with pointers | North, as (left urgency right): (7 4 (9 5 -)) |
| One side is always short | the rule: an empty place is never nearer on the left than on the right |
| The two lists are merged | only the two right sides are walked, and the more urgent one goes above: 3 comparisons |
| Everything is a merge | a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -) |
| Any element with an order | LeftistHeap&lt;Patient>, merged from two: Cat 2, then Ben 4, then Ann 6 |
| Good days and bad days | 1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons |

- **[The story, step by step](docs/leftist-heap-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(log n). |
| `first` | The smallest element, which stays in the heap. O(1). |
| `remove_first` | Takes the smallest element out: the two parts below it are merged. O(log n). |

The demo measures it, and prints:

```text
1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons
the 2,000 called in, one after another: best 0, average 10.1, worst 14 comparisons
first: O(1); merge, insert and remove_first: O(log n) at worst, whatever the order of arrival
space: O(n), two pointers and one number for each patient, where a heap in an array needs neither
```

## The operations in code

### `insert`

```cpp
/** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
void insert(const E &value) {
    top = join(top, new Node{value});
    count++;
}
```

From [leftist_heap.hpp](src/leftist_heap.hpp).

### `merge`

```cpp
/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(LeftistHeap &other) {
    if (&other != this) {
        top = join(top, other.top);
        count += other.count;
        other.top = nullptr;
        other.count = 0;
    }
}
```

From [leftist_heap.hpp](src/leftist_heap.hpp).

### `first`

```cpp
/** The smallest element, which stays in the heap. O(1). */
const E &first() const {
    if (top == nullptr) {
        throw std::underflow_error("underflow: the heap is empty");
    }
    return top->value;
}
```

From [leftist_heap.hpp](src/leftist_heap.hpp).

### `remove_first`

```cpp
/** Takes the smallest element out: the two parts below it are merged. O(log n). */
E remove_first() {
    E smallest = first();
    Node *gone = top;
    top = join(gone->left, gone->right);
    delete gone;
    count--;
    return smallest;
}
```

From [leftist_heap.hpp](src/leftist_heap.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void clear() {
    while (top != nullptr) {
        Node *next = top->left;
        if (next != nullptr) {
            top->left = next->right;
            next->right = top;
        } else {
            next = top->right;
            delete top;
        }
        top = next;
    }
}
```

```cpp
/** Puts the longer way on the left, and counts the way on the right again. */
static void settle(Node *node) {
    if (node->left == nullptr || (node->right != nullptr && node->left->way < node->right->way)) {
        Node *side = node->left;
        node->left = node->right;
        node->right = side;
    }
    node->way = node->right == nullptr ? 1 : node->right->way + 1;
}
```

```cpp
/** Merges two parts, either of which may be empty, and returns the top node. */
static Node *join(Node *one, Node *two) {
    Node *back = nullptr;                           /* the way back: each node on it points up for now */
    while (one != nullptr && two != nullptr) {
        if (two->value < one->value) {
            Node *other = one;
            one = two;
            two = other;
        }
        Node *next = one->right;
        one->right = back;
        back = one;
        one = next;
    }
    Node *upper = one == nullptr ? two : one;
    while (back != nullptr) {
        Node *above = back->right;
        back->right = upper;
        settle(back);
        upper = back;
        back = above;
    }
    return upper;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows two hospitals whose waiting lists become one. |
| [leftist_heap.hpp](src/leftist_heap.hpp) | A leftist heap: a heap of nodes with pointers, made for merging. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_leftist_heap.cpp](tests/test_leftist_heap.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-leftist-heap-v1](../04-leftist-heap-v1) | with loops, for one type of element |
| [04-leftist-heap-v2](../04-leftist-heap-v2) | recursively, for one type of element |
| **04-leftist-heap-v3** | with loops, for any type of element (this project) |
| [04-leftist-heap-v4](../04-leftist-heap-v4) | recursively, for any type of element |

---

Heaps and priority queues. Before this: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · Next: [Pairing Heap](../../heaps/05-pairing-heap-v1) · [All projects](../../index.md)
