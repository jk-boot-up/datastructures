# Interval Tree in Java

**The calendar of a meeting room: is it free, or does a new meeting clash with another?**

![Interval Tree](docs/images/structure.svg)

An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree.

The latest end is what makes it quick. When everything in a part has ended before the time in question, that whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at 10 do not clash.

This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a red-black tree can be added; a turned node works out its latest end again.

Written recursively, one call for each row.

## The example

Which meetings clash with this one?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Is the room free? | a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock |
| In order of the start | so keep them in a search tree, with earlier starts to the left and later ones to the right |
| Whole parts left out | 12-13: free, after looking at 3 meetings of 6 |
| Everybody to be asked | 10-14 clashes with 8-11, 11-12, 13-14 |
| A meeting called off | without 15-18, the latest ends above it are earlier: ((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -)) |
| Times of our own | whole hours are not enough, so a record with hours and minutes takes their place |
| Good days and bad days | 1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at |

- **[The story, step by step](docs/interval-tree-v4-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds an interval. Average O(log n), worst O(n). |
| `remove` | Takes an interval out. Average O(log n), worst O(n). |
| `anyClash` | Some interval that clashes with this one, or null when the time is free. Average O(log n), worst O(n). |
| `clashes` | All intervals that clash with this one, in order, separated by commas. Average O(k x log n) for k of them, worst O(n). |

The demo measures it, and prints:

```text
1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at
1,000 meetings booked from first to last: best 1, average 500.5, worst 1,000 meetings looked at
one clash: best O(1), average O(log n), worst O(n); the same for insert and remove
all clashes: average O(k x log n) for k of them, worst O(n)
the turns of an AVL tree would keep it low, and make the worst case O(log n)
space: O(n), one node for each meeting
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `insert`

```java
/** Adds an interval. Average O(log n), worst O(n). @return false if the same one was there */
public boolean insert(K start, K end) {
    check(start, end);
    int before = size;
    root = insert(root, start, end);
    return size > before;
}
```

From [GenericRecursiveIntervalTree.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTree.java).

### `remove`

```java
/** Takes an interval out. Average O(log n), worst O(n). @return false if it was not there */
public boolean remove(K start, K end) {
    int before = size;
    root = remove(root, start, end);
    return size < before;
}
```

From [GenericRecursiveIntervalTree.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTree.java).

### `anyClash`

```java
/** Some interval that clashes with this one, or null when the time is free. Average O(log n), worst O(n). */
public Node<K> anyClash(K start, K end) {
    check(start, end);
    return anyClash(root, start, end);
}
```

From [GenericRecursiveIntervalTree.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTree.java).

### `clashes`

```java
/** All intervals that clash with this one, in order, separated by commas. Average O(k x log n) for k of them, worst O(n). */
public String clashes(K start, K end) {
    check(start, end);
    StringBuilder out = new StringBuilder();
    clashes(root, start, end, out);
    return out.toString();
}
```

From [GenericRecursiveIntervalTree.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTree.java).

### The functions they use

```java
/** Works out a node's latest end from its own and those of the two nodes below it. */
private void tidy(Node<K> node) {
    node.latest = node.end;
    if (endsAfter(node.left, node.latest)) {
        node.latest = node.left.latest;
    }
    if (endsAfter(node.right, node.latest)) {
        node.latest = node.right.latest;
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericRecursiveIntervalTree.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTree.java) | An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree. |
| [GenericRecursiveIntervalTreeDemo.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTreeDemo.java) | Follows the calendar of one meeting room: is it free, and if not, which meetings clash? |
| [Lines.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/Node.java) | A node of the tree: an interval, the latest end in its part of the tree, and the two sides. |
| [StepCounter.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [Time.java](src/main/java/com/jk/explore/intervaltreegenericrecursive/Time.java) | A time of day of our own. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/intervaltreegenericrecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericRecursiveIntervalTreeTest.java](src/test/java/com/jk/explore/intervaltreegenericrecursive/GenericRecursiveIntervalTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [14-interval-tree-v1](../14-interval-tree-v1) | with loops, for one type of element |
| [14-interval-tree-v2](../14-interval-tree-v2) | recursively, for one type of element |
| [14-interval-tree-v3](../14-interval-tree-v3) | with loops, for any type of element |
| **14-interval-tree-v4** | recursively, for any type of element (this project) |

---

Trees. Before this: [Fenwick Tree](../../trees/13-fenwick-tree) · Next: [k-d Tree](../../trees/15-k-d-tree-v1) · [All projects](../../index.md)
