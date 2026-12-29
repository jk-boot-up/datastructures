# K-D Tree in Java

**The nearest bus stop: the map is cut in two again and again, so most of the stops need not be looked at.**

![K-D Tree](docs/images/structure.svg)

A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers; here it is two, x and y.

The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x again. To find the nearest stop, go to the side where you are standing, and look at the other side of a line only when the line is closer than the best stop so far.

Taking a stop out is awkward, because each node divides the map for all below it. Most programs build the tree again instead, and so this one has no removal.

Written with loops. The sides left for later wait in an array, which needs one place for each row.

## The example

The nearest bus stop to where you are standing. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Which bus stop is nearest? | a town has six stops, each with an x and a y on the map: Harbour 2,3, School 4,7, Library 5,4, Station 7,2, Market 8,1, Park 9,6 |
| Cut the map in two, again and again | Station has the middle x, so a line through it cuts the map into left and right |
| Standing at 9,2 | nearest: Market, after looking at 3 stops of 6 |
| Standing at 2,5 | nearest: Harbour, after looking at 4 |
| Stops on a part of the map | x from 4 to 8 and y from 1 to 4: Station, Library, Market |
| Good days and bad days | 1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at |

- **[The story, step by step](docs/k-d-tree-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a stop. Average O(log n), worst O(n). |
| `insertBalanced` | Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). |
| `nearest` | The stop nearest to a place, or null when there are no stops. Average O(log n), worst O(n). |
| `inside` | The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. |

The demo measures it, and prints:

```text
1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at
1,000 stops on one straight road, added from end to end, in 1,000 rows: best 2, average 501.5, worst 1,000
nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)
insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)
space: O(n), one node for each stop, and while searching one waiting place for each row
```

## The operations in code

### `insert`

```java
/** Adds a stop. Average O(log n), worst O(n). @return false if there is one in the same place */
public boolean insert(Stop stop) {
    Node above = null;
    Node node = root;
    boolean byX = true;
    int side = 0;
    int row = 1;
    while (node != null) {
        side = order(stop, node.stop, byX);
        if (side == 0) {
            return false;
        }
        above = node;
        node = side < 0 ? node.left : node.right;
        byX = !byX;
        row++;
    }
    Node fresh = new Node(stop, byX);
    if (above == null) {
        root = fresh;
    } else if (side < 0) {
        above.left = fresh;
    } else {
        above.right = fresh;
    }
    size++;
    rows = Math.max(rows, row);
    return true;
}
```

From [KdTree.java](src/main/java/com/jk/explore/kdtree/KdTree.java).

### `insertBalanced`

```java
/** Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). */
public void insertBalanced(Stop[] stops) {
    Stop[] all = stops.clone();
    int[] froms = new int[33];              // parts still to do; each is half as long as the one before
    int[] tos = new int[33];
    boolean[] byXs = new boolean[33];
    int waiting = 1;
    tos[0] = all.length - 1;
    byXs[0] = true;
    while (waiting > 0) {
        waiting--;
        int from = froms[waiting];
        int to = tos[waiting];
        boolean byX = byXs[waiting];
        if (from > to) {
            continue;
        }
        int middle = from + (to - from + 1) / 2;
        select(all, from, to, middle, byX);
        insert(all[middle]);
        froms[waiting] = middle + 1;
        tos[waiting] = to;
        byXs[waiting++] = !byX;
        froms[waiting] = from;
        tos[waiting] = middle - 1;
        byXs[waiting++] = !byX;
    }
}
```

From [KdTree.java](src/main/java/com/jk/explore/kdtree/KdTree.java).

### `nearest`

```java
/** The stop nearest to a place, or null when there are no stops. Average O(log n), worst O(n). */
public Stop nearest(int x, int y) {
    Node best = null;
    Node[] others = new Node[rows];         // the other sides of the lines, for later
    long[] gaps = new long[rows];
    int waiting = 0;
    Node node = root;
    while (node != null) {
        steps.look();
        if (best == null || distance(node, x, y) < distance(best, x, y)) {
            best = node;
        }
        long gap = gap(node, x, y);
        others[waiting] = gap < 0 ? node.right : node.left;
        gaps[waiting++] = gap;
        node = gap < 0 ? node.left : node.right;
        while (node == null && waiting > 0) {
            waiting--;
            if (gaps[waiting] * gaps[waiting] < distance(best, x, y)) {     // the line is closer than the best stop
                node = others[waiting];
            }
        }
    }
    return best == null ? null : best.stop;
}
```

From [KdTree.java](src/main/java/com/jk/explore/kdtree/KdTree.java).

### `inside`

```java
/** The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. */
public String inside(int fromX, int toX, int fromY, int toY) {
    StringBuilder out = new StringBuilder();
    Node[] parts = new Node[rows + 1];
    int waiting = 0;
    parts[waiting++] = root;
    while (waiting > 0) {
        Node node = parts[--waiting];
        if (node == null) {
            continue;
        }
        steps.look();
        Stop stop = node.stop;
        if (fromX <= stop.x() && stop.x() <= toX && fromY <= stop.y() && stop.y() <= toY) {
            out.append(out.length() > 0 ? ", " : "").append(stop.name());
        }
        if (node.byX ? stop.x() <= toX : stop.y() <= toY) {
            parts[waiting++] = node.right;
        }
        if (node.byX ? fromX <= stop.x() : fromY <= stop.y()) {
            parts[waiting++] = node.left;
        }
    }
    return out.toString();
}
```

From [KdTree.java](src/main/java/com/jk/explore/kdtree/KdTree.java).

### The functions they use

```java
/** Puts the stop that belongs in the middle there, with the smaller ones before it and the larger ones after it. */
private static void select(Stop[] all, int first, int last, int middle, boolean byX) {
    int from = first;
    int to = last;
    while (from < to) {
        Stop pivot = all[(from + to) / 2];
        int i = from;
        int j = to;
        while (i <= j) {
            while (order(all[i], pivot, byX) < 0) {
                i++;
            }
            while (order(all[j], pivot, byX) > 0) {
                j--;
            }
            if (i <= j) {
                Stop moved = all[i];
                all[i++] = all[j];
                all[j--] = moved;
            }
        }
        if (middle <= j) {
            to = j;
        } else if (middle >= i) {
            from = i;
        } else {
            return;
        }
    }
}
```

```java
/** By x, and by y when they are equal; or the other way round. */
private static int order(Stop a, Stop b, boolean byX) {
    int x = Integer.compare(a.x(), b.x());
    int y = Integer.compare(a.y(), b.y());
    return byX ? (x != 0 ? x : y) : (y != 0 ? y : x);
}
```

```java
/** The distance multiplied by itself, which is enough to compare two distances. */
private static long distance(Node node, int x, int y) {
    long dx = (long) x - node.stop.x();
    long dy = (long) y - node.stop.y();
    return dx * dx + dy * dy;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Costs.java](src/main/java/com/jk/explore/kdtree/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [KdTree.java](src/main/java/com/jk/explore/kdtree/KdTree.java) | A k-d tree: a search tree for places, which have more than one number each. |
| [KdTreeDemo.java](src/main/java/com/jk/explore/kdtree/KdTreeDemo.java) | Follows somebody in a town who wants to know the nearest bus stop. |
| [Lines.java](src/main/java/com/jk/explore/kdtree/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/kdtree/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [Node.java](src/main/java/com/jk/explore/kdtree/Node.java) | A node of the tree: a stop, and the line through it that divides the map in two. |
| [StepCounter.java](src/main/java/com/jk/explore/kdtree/StepCounter.java) | Counts what a tree operation costs, so the demo prints real numbers instead of claims. |
| [Stop.java](src/main/java/com/jk/explore/kdtree/Stop.java) | A bus stop: its name, and its place on the map. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/kdtree/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [KdTreeTest.java](src/test/java/com/jk/explore/kdtree/KdTreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **15-k-d-tree-v1** | with loops, for one type of element (this project) |
| [15-k-d-tree-v2](../15-k-d-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Interval Tree](../../trees/14-interval-tree-v1) · Next: [Quadtree](../../trees/16-quadtree-v1) · [All projects](../../index.md)
