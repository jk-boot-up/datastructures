# Segment Tree in Java

**Rain between any two days: sums of pairs, and of pairs of pairs, are kept ready, so a few of them give any answer.**

![Segment Tree](docs/images/structure.svg)

A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum for everything.

Any stretch of values is made of a few of these ready sums, so a question about it never reads all the values. A new value changes only the sums above it, one in each row. The same tree also keeps the largest value of each stretch, which running totals cannot do.

The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.

Written recursively: a node asks the two halves below it. Every call goes one row down, so the calls are only as deep as the tree has rows, and cannot overflow the call stack.

## The example

Rainfall between any two days of the year, with corrections. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Rain between any two days | a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4 |
| Sums of pairs, and pairs of those | the days:         3 0 5 2 8 1 0 4 |
| A few ready sums make the answer | sum(1, 6) = 16, from 4 sums: day 1, days 2 and 3, days 4 and 5, day 6 |
| A correction | day 2 was 7, not 5, so one number changes in each row |
| The wettest day | keep the largest of each pair as well, and the same steps find it |
| Good days and bad days | all 66,795 questions about a year of 365 days |

- **[The story, step by step](docs/segment-tree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `RecursiveSegmentTree` | Builds the tree from the values. O(n). |
| `set` | Puts a new value in place i, and corrects one sum in each row above. O(log n). |
| `sum` | The sum of the values from one place to another, both included. O(log n). |
| `largest` | The largest of the values from one place to another, both included. O(log n). |

The demo measures it, and prints:

```text
adding up the days: best 1, average 122.3, worst 365 numbers added
with the tree: best 1, average 6.4, worst 14 numbers added
sum and largest: best O(1), average and worst O(log n)
set: always O(log n), one number in each of the 10 rows; building: O(n)
space: O(n), here 1,024 sums for 365 days, since the lowest row has 512 places
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `RecursiveSegmentTree`

```java
/** Builds the tree from the values. O(n). */
public RecursiveSegmentTree(int[] values) {
    if (values.length == 0) {
        throw new IllegalArgumentException("a segment tree needs at least one value");
    }
    size = values.length;
    int places = 1;
    while (places < size) {
        places *= 2;
    }
    leaves = places;
    sums = new long[2 * leaves];
    largest = new int[2 * leaves];
    build(1, values);
}
```

From [RecursiveSegmentTree.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTree.java).

### `set`

```java
/** Puts a new value in place i, and corrects one sum in each row above. O(log n). */
public void set(int i, int value) {
    check(i, i);
    set(1, 0, leaves - 1, i, value);
}
```

From [RecursiveSegmentTree.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTree.java).

### `sum`

```java
/** The sum of the values from one place to another, both included. O(log n). */
public long sum(int from, int to) {
    check(from, to);
    return sum(1, 0, leaves - 1, from, to);
}
```

From [RecursiveSegmentTree.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTree.java).

### `largest`

```java
/** The largest of the values from one place to another, both included. O(log n). */
public int largest(int from, int to) {
    check(from, to);
    return largest(1, 0, leaves - 1, from, to);
}
```

From [RecursiveSegmentTree.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTree.java).

### The functions they use

```java
/** The part of the answer that lies below a node, which covers the places from first to last. */
private long sum(int node, int first, int last, int from, int to) {
    steps.enter();
    long sum = 0;                           // base case: nothing below this node is wanted
    if (from <= first && last <= to) {      // base case: all of it is wanted, and its sum is ready
        steps.touch();
        sum = sums[node];
    } else if (first <= to && from <= last) {
        int middle = (first + last) / 2;
        sum = sum(2 * node, first, middle, from, to) + sum(2 * node + 1, middle + 1, last, from, to);
    }
    steps.exit();
    return sum;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/segmenttreerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/segmenttreerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [RecursiveSegmentTree.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTree.java) | A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one sum for everything. |
| [RecursiveSegmentTreeDemo.java](src/main/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTreeDemo.java) | Follows a weather station: how much rain fell between any two days, when old numbers may be corrected. |
| [StepCounter.java](src/main/java/com/jk/explore/segmenttreerecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/segmenttreerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveSegmentTreeTest.java](src/test/java/com/jk/explore/segmenttreerecursive/RecursiveSegmentTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [12-segment-tree-v1](../12-segment-tree-v1) | with loops, for one type of element |
| **12-segment-tree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [Ternary Search Tree](../../trees/11-ternary-search-tree-v1) · Next: [Fenwick Tree](../../trees/13-fenwick-tree) · [All projects](../../index.md)
