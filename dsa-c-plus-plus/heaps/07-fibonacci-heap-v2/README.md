# Fibonacci Heap in C++

**A satnav keeps finding better times, so a value must become smaller at almost no cost.**

![Fibonacci Heap](docs/images/structure.svg)

A Fibonacci heap: a ring of trees, made for elements that often become smaller.

In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the trees do not become thin.

The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are joined, until all these numbers are different.

The element type needs only <.

## The example

A sat-nav improving its best-known times as roads are checked. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A satnav looks for the quickest way | Home in 0: Ash takes 4 |
| A new time is a tree of its own | nine times come in, and each stands alone in a ring: 3 \| 12 \| 7 \| 15 \| 9 \| 20 \| 11 \| 18 \| 14 |
| Tidied up when the first one leaves | 3 leaves, and trees with equally many right below the top are joined, 7 times |
| A time becomes smaller | the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut |
| Nobody loses two | the 14 becomes a 5 and is taken off, and the 18 below it comes along |
| Any element with an order | FibonacciHeap&lt;Way>: the best is 45 min, 60 km |
| Good days and bad days | 1,000 times come in, with nothing to do; the first removal after that joins 994 trees |

- **[The story, step by step](docs/fibonacci-heap-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `first` | The node with the smallest element, which stays in the heap. O(1). |
| `insert` | Insertion: one more tree in the ring. Returns the node, which is needed to make its value smaller. O(1). |
| `merge` | Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). |
| `decrease` | Makes an element of this heap smaller. O(1) on average over many operations. |
| `remove_first` | Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. |

The demo measures it, and prints:

```text
each of the 1,000 becomes smaller: best 0, average 0.6, worst 4 cuts
all 1,000 are taken out: best 0, average 7.0, worst 564 trees joined
first, insert and merge: O(1); decrease: O(1) on average over many
remove_first: average O(log n) over many, worst O(n) for a single one
space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker
```

## The operations in code

### `first`

```cpp
/** The node with the smallest element, which stays in the heap. O(1). */
const Node *first() const {
    if (top == nullptr) {
        throw std::underflow_error("underflow: the heap is empty");
    }
    return top;
}
```

From [fibonacci_heap.hpp](src/fibonacci_heap.hpp).

### `insert`

```cpp
/** Insertion: one more tree in the ring. Returns the node, which is needed to make its value smaller. O(1). */
Node *insert(const E &value) {
    Node *node = new Node(value);
    add_tree(node);
    count++;
    return node;
}
```

From [fibonacci_heap.hpp](src/fibonacci_heap.hpp).

### `merge`

```cpp
/** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
void merge(FibonacciHeap &other) {
    if (&other == this || other.top == nullptr) {
        return;
    }
    if (top == nullptr) {
        top = other.top;
    } else {
        Node *end = top->left, *other_end = other.top->left;
        end->right = other.top;
        other.top->left = end;
        other_end->right = top;
        top->left = other_end;
        if (other.top->value < top->value) {
            top = other.top;
        }
    }
    count += other.count;
    other.top = nullptr;
    other.count = 0;
}
```

From [fibonacci_heap.hpp](src/fibonacci_heap.hpp).

### `decrease`

```cpp
/** Makes an element of this heap smaller. O(1) on average over many operations. */
void decrease(Node *node, const E &value) {
    if (node->value < value) {
        throw std::invalid_argument("the new value is larger than the old one");
    }
    node->value = value;
    Node *above = node->above;
    if (above != nullptr && value < above->value) {
        take_off(node);
        while (above->above != nullptr && above->lost_one) {        /* it loses its second one, so it goes too */
            Node *next = above->above;
            take_off(above);
            above = next;
        }
        above->lost_one = above->above != nullptr;
    }
    if (value < top->value) {
        top = node;
    }
}
```

From [fibonacci_heap.hpp](src/fibonacci_heap.hpp).

### `remove_first`

```cpp
/** Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. */
E remove_first() {
    E smallest = first()->value;
    Node *rest = without_first();
    top = nullptr;
    tidy_up(rest);
    count--;
    return smallest;
}
```

From [fibonacci_heap.hpp](src/fibonacci_heap.hpp).

### The functions they use

```cpp
/** Deletes the first node; the ones below it become trees of their own. Returns a node of the ring that is left. */
Node *without_first() {
    Node *gone = top;
    while (gone->below != nullptr) {
        Node *child = gone->below;
        leave_ring(child);
        child->above = nullptr;
        child->lost_one = false;
        join_ring(gone, child);
    }
    Node *rest = gone->right == gone ? nullptr : gone->right;
    leave_ring(gone);
    delete gone;
    return rest;
}
```

```cpp
/** Joins trees whose tops have the same number of children, until there are no two alike. */
void tidy_up(Node *ring) {
    Node *trees[MOST_CHILDREN] = {};        /* the tree whose top has 0, 1, 2, ... children */
    while (ring != nullptr) {
        Node *tree = ring;
        ring = tree->right == tree ? nullptr : tree->right;
        leave_ring(tree);
        while (trees[tree->children] != nullptr) {
            Node *other = trees[tree->children];
            trees[tree->children] = nullptr;
            tree = link(other, tree);
        }
        trees[tree->children] = tree;
    }
    for (Node *tree : trees) {
        if (tree != nullptr) {
            add_tree(tree);
        }
    }
}
```

```cpp
/** Hangs the larger one of two tops below the smaller one. */
static Node *link(Node *a, Node *b) {
    Node *upper = b->value < a->value ? b : a;
    Node *under = upper == a ? b : a;
    under->above = upper;
    if (upper->below == nullptr) {
        upper->below = under;
    } else {
        join_ring(upper->below, under);
    }
    upper->children++;
    return upper;
}
```

```cpp
/** Puts a single node to the left of another one, which is the end of the ring that begins there. */
static void join_ring(Node *place, Node *node) {
    node->left = place->left;
    node->right = place;
    place->left->right = node;
    place->left = node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a satnav that knows a time for each town, and finds better times as it checks the roads. |
| [fibonacci_heap.hpp](src/fibonacci_heap.hpp) | A Fibonacci heap: a ring of trees, made for elements that often become smaller. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_fibonacci_heap.cpp](tests/test_fibonacci_heap.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-fibonacci-heap-v1](../07-fibonacci-heap-v1) | with loops, for one type of element |
| **07-fibonacci-heap-v2** | with loops, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binomial Heap](../../heaps/06-binomial-heap-v1) · Next: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · [All projects](../../index.md)
