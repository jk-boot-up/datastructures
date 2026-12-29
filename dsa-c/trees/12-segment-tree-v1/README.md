# Segment Tree in C

**Rain between any two days: sums of pairs, and of pairs of pairs, are kept ready, so a few of them give any answer.**

![Segment Tree](docs/images/structure.svg)

A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum for everything.

Any stretch of values is made of a few of these ready sums, so a question about it never reads all the values. A new value changes only the sums above it, one in each row. The same tree also keeps the largest value of each stretch, which running totals cannot do.

The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.

## The example

Rainfall between any two days of the year, with corrections. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Rain between any two days | a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4 |
| Sums of pairs, and pairs of those | the days:         3 0 5 2 8 1 0 4 |
| A few ready sums make the answer | sum from 1 to 6: 16, from 4 sums: day 1, days 2 and 3, days 4 and 5, day 6 |
| A correction | day 2 was 7, not 5, so one number changes in each row |
| The wettest day | keep the largest of each pair as well, and the same steps find it |
| Good days and bad days | all 66795 questions about a year of 365 days |

- **[The story, step by step](docs/segment-tree-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `create` | Builds the tree from the values, which it copies. O(n). |
| `set` | Puts a new value in place i, and corrects one sum in each row above. O(log n). |
| `sum` | The sum of the values from one place to another, both included. O(log n). |
| `largest` | The largest of the values from one place to another, both included. O(log n). |

The demo measures it, and prints:

```text
adding up the days: best 1, average 122.3, worst 365 numbers added
with the tree: best 1, average 6.4, worst 14 numbers added
sum and largest: best O(1), average and worst O(log n)
set: always O(log n), one number in each of the 10 rows; building: O(n)
space: O(n), here 1024 sums for 365 days, since the lowest row has 512 places
```

## The operations in code

### `create`

```c
Status create(SegmentTree *tree, const int *values, int size) {
    *tree = (SegmentTree) {0};
    if (size <= 0) {
        return STATUS_NO_VALUES;
    }
    int leaves = 1;
    while (leaves < size) {
        leaves *= 2;
    }
    struct node *nodes = calloc(2 * (size_t) leaves, sizeof *nodes);
    if (nodes == NULL) {
        return STATUS_NO_MEMORY;
    }
    *tree = (SegmentTree) {nodes, size, leaves};
    for (int i = 0; i < leaves; i++) {          /* the lowest row holds the values themselves */
        nodes[leaves + i] = i < size ? (struct node) {values[i], values[i]} : NOTHING;
    }
    for (int node = leaves - 1; node >= 1; node--) {
        nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
    }
    return STATUS_OK;
}
```

From [segment_tree.c](src/segment_tree.c).

### `set`

```c
Status set(SegmentTree *tree, int i, int value) {
    if (!is_inside(tree, i, i)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    int node = tree->leaves + i;
    tree->nodes[node] = (struct node) {value, value};
    for (node /= 2; node >= 1; node /= 2) {
        tree->nodes[node] = combined(tree->nodes[2 * node], tree->nodes[2 * node + 1]);
    }
    return STATUS_OK;
}
```

From [segment_tree.c](src/segment_tree.c).

### `sum`

```c
Status sum(const SegmentTree *tree, int from, int to, long long *out) {
    if (!is_inside(tree, from, to)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    *out = stretch(tree, from, to).sum;
    return STATUS_OK;
}
```

From [segment_tree.c](src/segment_tree.c).

### `largest`

```c
Status largest(const SegmentTree *tree, int from, int to, int *out) {
    if (!is_inside(tree, from, to)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    *out = stretch(tree, from, to).largest;
    return STATUS_OK;
}
```

From [segment_tree.c](src/segment_tree.c).

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a weather station: how much rain fell between any two days, when old numbers may be corrected. |
| [segment_tree.c](src/segment_tree.c) | The segment tree's operations, written with loops. |
| [segment_tree.h](src/segment_tree.h) | A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum for everything. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_segment_tree.c](tests/test_segment_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **12-segment-tree-v1** | with loops, for one type of element (this project) |
| [12-segment-tree-v2](../12-segment-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · Next: [Fenwick Tree](../../trees/13-fenwick-tree) · [All projects](../../index.md)
