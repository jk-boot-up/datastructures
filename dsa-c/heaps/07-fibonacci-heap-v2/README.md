# Fibonacci Heap in C

**A satnav keeps finding better times, so a value must become smaller at almost no cost.**

![Fibonacci Heap](docs/images/structure.svg)

A Fibonacci heap: a ring of trees, made for elements that often become smaller.

In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the trees do not become thin.

The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are joined, until all these numbers are different.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

A sat-nav improving its best-known times as roads are checked. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| A satnav looks for the quickest way | Home in 0: Ash takes 4 |
| A new time is a tree of its own | nine times come in, and each stands alone in a ring: 3 \| 12 \| 7 \| 15 \| 9 \| 20 \| 11 \| 18 \| 14 |
| Tidied up when the first one leaves | 3 leaves, and trees with equally many right below the top are joined, 7 times |
| A time becomes smaller | the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut |
| Nobody loses two | the 14 becomes a 5 and is taken off, and the 18 below it comes along |
| Any element with an order | a heap of structs: the best is 45 min, 60 km |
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
| `insert` | Insertion: one more tree in the ring. O(1). |
| `merge` | Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). |
| `decrease` | Makes an element of this heap smaller. O(1) on average over many operations. |
| `get_first` | The smallest element, which stays in the heap. O(1). |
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

### `insert`

```c
/** Insertion: one more tree in the ring. O(1). */
Status insert(FibonacciHeap *heap, const void *value, struct node **node) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->left = fresh->right = fresh;
    add_tree(heap, fresh);
    heap->size++;
    if (node != NULL) {
        *node = fresh;
    }
    return STATUS_OK;
}
```

From [fibonacci_heap.c](src/fibonacci_heap.c).

### `merge`

```c
/** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
void merge(FibonacciHeap *heap, FibonacciHeap *other) {
    if (other == heap || other->first == NULL) {
        return;
    }
    if (heap->first == NULL) {
        heap->first = other->first;
    } else {
        struct node *end = heap->first->left, *other_end = other->first->left;
        end->right = other->first;
        other->first->left = end;
        other_end->right = heap->first;
        heap->first->left = other_end;
        if (smaller(heap, other->first->value, heap->first->value)) {
            heap->first = other->first;
        }
    }
    heap->size += other->size;
    other->first = NULL;
    other->size = 0;
}
```

From [fibonacci_heap.c](src/fibonacci_heap.c).

### `decrease`

```c
/** Makes an element of this heap smaller. O(1) on average over many operations. */
Status decrease(FibonacciHeap *heap, struct node *node, const void *value) {
    if (smaller(heap, node->value, value)) {
        return STATUS_NOT_SMALLER;
    }
    node->value = value;
    struct node *above = node->above;
    if (above != NULL && smaller(heap, value, above->value)) {
        take_off(heap, node);
        while (above->above != NULL && above->lost_one) {       /* it loses its second one, so it goes too */
            struct node *next = above->above;
            take_off(heap, above);
            above = next;
        }
        above->lost_one = above->above != NULL;
    }
    if (smaller(heap, value, heap->first->value)) {
        heap->first = node;
    }
    return STATUS_OK;
}
```

From [fibonacci_heap.c](src/fibonacci_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(1). */
Status get_first(const FibonacciHeap *heap, const void **value) {
    if (heap->first == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->first->value;
    return STATUS_OK;
}
```

From [fibonacci_heap.c](src/fibonacci_heap.c).

### `remove_first`

```c
/** Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. */
Status remove_first(FibonacciHeap *heap, const void **value) {
    Status status = get_first(heap, value);
    if (status == STATUS_OK) {
        struct node *rest = without_first(heap);
        heap->first = NULL;
        tidy_up(heap, rest);
        heap->size--;
    }
    return status;
}
```

From [fibonacci_heap.c](src/fibonacci_heap.c).

### The functions they use

```c
/** Puts a single node to the left of another one, which is the end of the ring that begins there. */
static void join_ring(struct node *place, struct node *node) {
    node->left = place->left;
    node->right = place;
    place->left->right = node;
    place->left = node;
}
```

```c
/** Takes a node out of its ring. The node above it must not point at it any more. */
static void leave_ring(struct node *node) {
    if (node->above != NULL) {
        node->above->children--;
        if (node->above->below == node) {
            node->above->below = node->right == node ? NULL : node->right;
        }
    }
    node->left->right = node->right;
    node->right->left = node->left;
    node->left = node->right = node;
}
```

```c
/** Joins trees whose tops have the same number of children, until there are no two alike. */
static void tidy_up(FibonacciHeap *heap, struct node *ring) {
    struct node *trees[MOST_CHILDREN] = {NULL};         /* the tree whose top has 0, 1, 2, ... children */
    while (ring != NULL) {
        struct node *top = ring;
        ring = top->right == top ? NULL : top->right;
        leave_ring(top);
        while (trees[top->children] != NULL) {
            struct node *other = trees[top->children];
            trees[top->children] = NULL;
            top = link_trees(heap, other, top);
        }
        trees[top->children] = top;
    }
    for (int i = 0; i < MOST_CHILDREN; i++) {
        if (trees[i] != NULL) {
            add_tree(heap, trees[i]);
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a satnav that knows a time for each town, and finds better times as it checks the roads. |
| [fibonacci_heap.c](src/fibonacci_heap.c) | The heap's operations. |
| [fibonacci_heap.h](src/fibonacci_heap.h) | A Fibonacci heap: a ring of trees, made for elements that often become smaller. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_fibonacci_heap.c](tests/test_fibonacci_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [07-fibonacci-heap-v1](../07-fibonacci-heap-v1) | with loops, for one type of element |
| **07-fibonacci-heap-v2** | with loops, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Binomial Heap](../../heaps/06-binomial-heap-v1) · Next: [Adjacency Matrix](../../graphs/01-adjacency-matrix-v1) · [All projects](../../index.md)
