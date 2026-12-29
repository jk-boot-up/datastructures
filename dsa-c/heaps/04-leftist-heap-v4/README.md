# Leftist Heap in C

**Two hospitals merge their waiting lists: only two short sides are walked, and the rest is not touched.**

![Leftist Heap](docs/images/structure.svg)

A leftist heap: a heap of nodes with pointers, made for merging.

No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.

Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge: a new element is a heap of one, and when the first is taken, the two parts below it are merged. Merging is written recursively, one call for each step along those ways.

The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's comparison function.

## The example

Merging two hospitals' waiting lists. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| One of two hospitals closes | two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes |
| A heap with pointers | North, as (left urgency right): (7 4 (9 5 -)) |
| One side is always short | the rule: an empty place is never nearer on the left than on the right |
| The two lists are merged | only the two right sides are walked, and the more urgent one goes above: 3 comparisons |
| Everything is a merge | a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -) |
| Any element with an order | a heap of structs, merged from two: Cat 2, then Ben 4, then Ann 6 |
| Good days and bad days | 1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons |

- **[The story, step by step](docs/leftist-heap-v4-explained.md)**, with a picture for each step and what the demo prints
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
| `get_first` | The smallest element, which stays in the heap. O(1). |
| `remove_first` | Takes the smallest element out: the two parts below it are merged. O(log n). |

The demo measures it, and prints:

```text
1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons
the 2,000 called in, one after another: best 0, average 10.1, worst 14 comparisons
first: O(1); merge, insert and remove_first: O(log n) at worst, whatever the order of arrival
space: O(n), two pointers and one number for each patient, where a heap in an array needs neither
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```c
/** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
Status insert(LeftistHeap *heap, const void *value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->way = 1;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}
```

From [leftist_heap.c](src/leftist_heap.c).

### `merge`

```c
/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(LeftistHeap *heap, LeftistHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}
```

From [leftist_heap.c](src/leftist_heap.c).

### `get_first`

```c
/** The smallest element, which stays in the heap. O(1). */
Status get_first(const LeftistHeap *heap, const void **value) {
    if (heap->root == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->root->value;
    return STATUS_OK;
}
```

From [leftist_heap.c](src/leftist_heap.c).

### `remove_first`

```c
/** Takes the smallest element out: the two parts below it are merged. O(log n). */
Status remove_first(LeftistHeap *heap, const void **value) {
    struct node *gone = heap->root;
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = gone->value;
    heap->root = join(heap, gone->left, gone->right);
    free(gone);
    heap->size--;
    return STATUS_OK;
}
```

From [leftist_heap.c](src/leftist_heap.c).

### The functions they use

```c
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(LeftistHeap *heap) {
    struct node *top = heap->root;
    while (top != NULL) {
        struct node *next = top->left;
        if (next != NULL) {
            top->left = next->right;
            next->right = top;
        } else {
            next = top->right;
            free(top);
        }
        top = next;
    }
    heap->root = NULL;
    heap->size = 0;
}
```

```c
/** Puts the longer way on the left, and counts the way on the right again. */
static void settle(struct node *node) {
    if (node->left == NULL || (node->right != NULL && node->left->way < node->right->way)) {
        struct node *side = node->left;
        node->left = node->right;
        node->right = side;
    }
    node->way = node->right == NULL ? 1 : node->right->way + 1;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows two hospitals whose waiting lists become one. |
| [leftist_heap.c](src/leftist_heap.c) | The heap's operations, written recursively. |
| [leftist_heap.h](src/leftist_heap.h) | A leftist heap: a heap of nodes with pointers, made for merging. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_leftist_heap.c](tests/test_leftist_heap.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [04-leftist-heap-v1](../04-leftist-heap-v1) | with loops, for one type of element |
| [04-leftist-heap-v2](../04-leftist-heap-v2) | recursively, for one type of element |
| [04-leftist-heap-v3](../04-leftist-heap-v3) | with loops, for any type of element |
| **04-leftist-heap-v4** | recursively, for any type of element (this project) |

---

Heaps and priority queues. Before this: [Indexed Priority Queue](../../heaps/03-indexed-priority-queue-v1) · Next: [Pairing Heap](../../heaps/05-pairing-heap-v1) · [All projects](../../index.md)
