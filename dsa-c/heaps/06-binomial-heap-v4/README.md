# Binomial Heap in C

**Two chess clubs merge their tournaments, just as two numbers are added.**

![Binomial Heap](docs/images/structure.svg)

A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.

In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.

To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick. The adding is written recursively, one call for each size.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

Merging tournaments of players in logarithmic time. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Two winners play | a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best |
| Every number is a sum of these | the North club has 7 players, and 7 is 1 + 2 + 4: 5 \| 1(8) \| 2(4(9) 6) |
| Merging is adding | 1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8 |
| The best player leaves | the winners are compared, and 1 is the best and leaves |
| From the best to the last | 2, 3, 4, 5, 6, 7, 8, 9, 10 |
| Any element with an order | a heap of structs: Ben 10, then Cat 20, then Ann 30 |
| Good days and bad days | 1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons |

- **[The story, step by step](docs/binomial-heap-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `get_first` | The smallest element, which stays in the heap. O(log n). |
| `remove_first` | Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). |

The demo measures it, and prints:

```text
1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons
the best one leaves, 2,000 times: best 0, average 11.8, worst 18 comparisons
insert: O(1) on average, O(log n) at worst; first, merge and remove_first: O(log n)
space: O(n), two pointers and one number for each player
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```c
/** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
Status insert(BinomialHeap *heap, const void *value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->size = 1;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}
```

From [binomial_heap.c](src/binomial_heap.c).

### `merge`

```c
/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(BinomialHeap *heap, BinomialHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}
```

From [binomial_heap.c](src/binomial_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(log n). */
Status get_first(const BinomialHeap *heap, const void **value) {
    const struct node *smallest = smallest_top(heap);
    if (smallest == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = smallest->value;
    return STATUS_OK;
}
```

From [binomial_heap.c](src/binomial_heap.c).

### `remove_first`

```c
/** Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). */
Status remove_first(BinomialHeap *heap, const void **value) {
    struct node *gone = smallest_top(heap);
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    struct node **link_to_it = &heap->root;
    while (*link_to_it != gone) {
        link_to_it = &(*link_to_it)->next;
    }
    *link_to_it = gone->next;
    struct node *trees = NULL;                  /* the ones below it, turned round: the smallest tree first */
    for (struct node *tree = gone->below; tree != NULL; ) {
        struct node *next = tree->next;
        tree->next = trees;
        trees = tree;
        tree = next;
    }
    heap->root = join(heap, heap->root, trees);
    heap->size--;
    *value = gone->value;
    free(gone);
    return STATUS_OK;
}
```

From [binomial_heap.c](src/binomial_heap.c).

### The functions they use

```c
/** Frees every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
void destroy(BinomialHeap *heap) {
    struct node *top = heap->root;
    while (top != NULL) {
        struct node *next = top->below;
        if (next != NULL) {
            top->below = next->next;
            next->next = top;
        } else {
            next = top->next;
            free(top);
        }
        top = next;
    }
    heap->root = NULL;
    heap->size = 0;
}
```

## The files

| File | What is in it |
| --- | --- |
| [binomial_heap.c](src/binomial_heap.c) | The heap's operations, written recursively. |
| [binomial_heap.h](src/binomial_heap.h) | A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size. |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_binomial_heap.c](tests/test_binomial_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [06-binomial-heap-v1](../06-binomial-heap-v1) | with loops, for one type of element |
| [06-binomial-heap-v2](../06-binomial-heap-v2) | recursively, for one type of element |
| [06-binomial-heap-v3](../06-binomial-heap-v3) | with loops, for any type of element |
| **06-binomial-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Pairing Heap](../../heaps/05-pairing-heap-v1) · Next: [Fibonacci Heap](../../heaps/07-fibonacci-heap-v1) · [All projects](../../index.md)
