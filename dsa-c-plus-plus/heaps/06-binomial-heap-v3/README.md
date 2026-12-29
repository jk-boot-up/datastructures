# Binomial Heap in C++

**Two chess clubs merge their tournaments, just as two numbers are added.**

![Binomial Heap](docs/images/structure.svg)

A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.

In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.

To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick. The adding is written as a loop over the sizes.

The element type needs only <.

## The example

Merging tournaments of players in logarithmic time. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Two winners play | a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best |
| Every number is a sum of these | the North club has 7 players, and 7 is 1 + 2 + 4: 5 \| 1(8) \| 2(4(9) 6) |
| Merging is adding | 1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8 |
| The best player leaves | the winners are compared, and 1 is the best and leaves |
| From the best to the last | 2, 3, 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | BinomialHeap&lt;Player>: Ben 10, then Cat 20, then Ann 30 |
| Good days and bad days | 1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons |

- **[The story, step by step](docs/binomial-heap-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). |
| `merge` | Takes every element of another heap, which is empty afterwards. O(log n). |
| `first` | The smallest element, which stays in the heap. O(log n). |
| `remove_first` | Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). |

The demo measures it, and prints:

```text
1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons
the best one leaves, 2,000 times: best 0, average 11.8, worst 18 comparisons
insert: O(1) on average, O(log n) at worst; first, merge and remove_first: O(log n)
space: O(n), two pointers and one number for each player
```

## The operations in code

### `insert`

```cpp
/** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
void insert(const E &value) {
    top = join(top, new Node{value});
    count++;
}
```

From [binomial_heap.hpp](src/binomial_heap.hpp).

### `merge`

```cpp
/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(BinomialHeap &other) {
    if (&other != this) {
        top = join(top, other.top);
        count += other.count;
        other.top = nullptr;
        other.count = 0;
    }
}
```

From [binomial_heap.hpp](src/binomial_heap.hpp).

### `first`

```cpp
/** The smallest element, which stays in the heap. O(log n). */
const E &first() const {
    return smallest_top()->value;
}
```

From [binomial_heap.hpp](src/binomial_heap.hpp).

### `remove_first`

```cpp
/** Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). */
E remove_first() {
    Node *gone = smallest_top();
    Node **link_to_it = &top;
    while (*link_to_it != gone) {
        link_to_it = &(*link_to_it)->next;
    }
    *link_to_it = gone->next;
    Node *trees = nullptr;                  /* the ones below it, turned round: the smallest tree first */
    for (Node *tree = gone->below; tree != nullptr; ) {
        Node *next = tree->next;
        tree->next = trees;
        trees = tree;
        tree = next;
    }
    top = join(top, trees);
    E smallest = gone->value;
    delete gone;
    count--;
    return smallest;
}
```

From [binomial_heap.hpp](src/binomial_heap.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
void clear() {
    while (top != nullptr) {
        Node *next = top->below;
        if (next != nullptr) {
            top->below = next->next;
            next->next = top;
        } else {
            next = top->next;
            delete top;
        }
        top = next;
    }
}
```

```cpp
/** The top of the tree with the smallest element. There are at most log2(n) + 1 trees to look at. */
Node *smallest_top() const {
    if (top == nullptr) {
        throw std::underflow_error("underflow: the heap is empty");
    }
    Node *smallest = top;
    for (Node *tree = top->next; tree != nullptr; tree = tree->next) {
        if (tree->value < smallest->value) {
            smallest = tree;
        }
    }
    return smallest;
}
```

```cpp
/** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
static Node *link(Node *a, Node *b) {
    Node *upper = b->value < a->value ? b : a;
    Node *under = upper == a ? b : a;
    under->next = upper->below;
    upper->below = under;
    upper->size *= 2;
    return upper;
}
```

```cpp
/** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
static Node *join(Node *a, Node *b) {
    Node *first = nullptr;
    Node *last = nullptr;
    Node *carry = nullptr;
    while (carry != nullptr || (a != nullptr && b != nullptr)) {
        int size = carry != nullptr ? carry->size : a->size < b->size ? a->size : b->size;
        Node *one = carry;
        carry = nullptr;
        if (a != nullptr && a->size == size) {
            Node *rest = a->next;
            if (one == nullptr) {
                one = a;
            } else {
                carry = link(one, a);
                one = nullptr;
            }
            a = rest;
        }
        if (b != nullptr && b->size == size) {
            Node *rest = b->next;
            if (one == nullptr) {
                one = b;
            } else {
                carry = link(one, b);
                one = nullptr;
            }
            b = rest;
        }
        if (one != nullptr) {          /* the only one of its size, so it stays */
            if (last == nullptr) {
                first = one;
            } else {
                last->next = one;
            }
            last = one;
        }
    }
    Node *others = a == nullptr ? b : a;
    if (last == nullptr) {
        return others;
    }
    last->next = others;
    return first;
}
```

## The files

| File | What is in it |
| --- | --- |
| [binomial_heap.hpp](src/binomial_heap.hpp) | A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size. |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binomial_heap.cpp](tests/test_binomial_heap.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-binomial-heap-v1](../06-binomial-heap-v1) | with loops, for one type of element |
| [06-binomial-heap-v2](../06-binomial-heap-v2) | recursively, for one type of element |
| **06-binomial-heap-v3** | with loops, for any type of element (this project) |
| [06-binomial-heap-v4](../06-binomial-heap-v4) | recursively, for any type of element |

---

Heaps and priority queues. Before this: [Pairing Heap](../../heaps/05-pairing-heap-v1) · Next: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · [All projects](../../index.md)
