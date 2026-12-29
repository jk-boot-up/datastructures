# Interval Tree in Java

**The calendar of a meeting room: is it free, or does a new meeting clash with another?**

![Interval Tree](docs/images/structure.svg)

An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree.

The latest end is what makes it quick. When everything in a part has ended before the time in question, that whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at 10 do not clash.

This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a red-black tree can be added; a turned node works out its latest end again.

Written with loops. Each node knows the node above it, so a loop can also go back up.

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

- **[The story, step by step](docs/interval-tree-v3-explained.md)**, with a picture for each step and what the demo prints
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

## The operations in code

### `insert`

```java
/** Adds an interval. Average O(log n), worst O(n). @return false if the same one was there */
public boolean insert(K start, K end) {
    check(start, end);
    Node<K> above = null;
    Node<K> node = root;
    int c = 0;
    while (node != null) {
        c = order(start, end, node);
        if (c == 0) {
            return false;
        }
        above = node;
        node = c < 0 ? node.left : node.right;
    }
    Node<K> fresh = new Node<>(start, end);
    fresh.above = above;
    if (above == null) {
        root = fresh;
    } else if (c < 0) {
        above.left = fresh;
    } else {
        above.right = fresh;
    }
    tidyFrom(above);
    size++;
    return true;
}
```

From [GenericIntervalTree.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTree.java).

### `remove`

```java
/** Takes an interval out. Average O(log n), worst O(n). @return false if it was not there */
public boolean remove(K start, K end) {
    Node<K> node = root;
    while (node != null) {
        int c = order(start, end, node);
        if (c == 0) {
            break;
        }
        node = c < 0 ? node.left : node.right;
    }
    if (node == null) {
        return false;
    }
    if (node.left != null && node.right != null) {      // two sides: the next interval takes this place
        Node<K> next = node.right;
        while (next.left != null) {
            next = next.left;
        }
        node.start = next.start;
        node.end = next.end;
        node = next;
    }
    Node<K> below = node.left == null ? node.right : node.left;
    Node<K> above = node.above;
    if (below != null) {
        below.above = above;
    }
    if (above == null) {
        root = below;
    } else if (above.left == node) {
        above.left = below;
    } else {
        above.right = below;
    }
    tidyFrom(above);
    size--;
    return true;
}
```

From [GenericIntervalTree.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTree.java).

### `anyClash`

```java
/** Some interval that clashes with this one, or null when the time is free. Average O(log n), worst O(n). */
public Node<K> anyClash(K start, K end) {
    check(start, end);
    Node<K> node = root;
    while (node != null) {
        steps.look();
        if (clash(node, start, end)) {
            break;
        }
        // Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right.
        node = endsAfter(node.left, start) ? node.left : node.right;
    }
    return node;
}
```

From [GenericIntervalTree.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTree.java).

### `clashes`

```java
/** All intervals that clash with this one, in order, separated by commas. Average O(k x log n) for k of them, worst O(n). */
public String clashes(K start, K end) {
    check(start, end);
    StringBuilder out = new StringBuilder();
    Node<K> node = endsAfter(root, start) ? first(root, start) : null;
    while (node != null && compare(node.start, end) < 0) {
        if (clash(node, start, end)) {
            list(node, out);
        }
        if (endsAfter(node.right, start)) {
            node = first(node.right, start);
        } else {                            // up, until we come from the left
            while (node.above != null && node == node.above.right) {
                node = node.above;
            }
            node = node.above;
        }
    }
    return out.toString();
}
```

From [GenericIntervalTree.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTree.java).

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
| [Costs.java](src/main/java/com/jk/explore/intervaltreegeneric/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [GenericIntervalTree.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTree.java) | An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree. |
| [GenericIntervalTreeDemo.java](src/main/java/com/jk/explore/intervaltreegeneric/GenericIntervalTreeDemo.java) | Follows the calendar of one meeting room: is it free, and if not, which meetings clash? |
| [Lines.java](src/main/java/com/jk/explore/intervaltreegeneric/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/intervaltreegeneric/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/intervaltreegeneric/Node.java) | A node of the tree: an interval, the latest end in its part of the tree, and the two sides. |
| [StepCounter.java](src/main/java/com/jk/explore/intervaltreegeneric/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [Time.java](src/main/java/com/jk/explore/intervaltreegeneric/Time.java) | A time of day of our own. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/intervaltreegeneric/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [GenericIntervalTreeTest.java](src/test/java/com/jk/explore/intervaltreegeneric/GenericIntervalTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [14-interval-tree-v1](../14-interval-tree-v1) | with loops, for one type of element |
| [14-interval-tree-v2](../14-interval-tree-v2) | recursively, for one type of element |
| **14-interval-tree-v3** | with loops, for any type of element (this project) |
| [14-interval-tree-v4](../14-interval-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Fenwick Tree](../../trees/13-fenwick-tree) · Next: [k-d Tree](../../trees/15-k-d-tree-v1) · [All projects](../../index.md)
