# Quadtree in Java

**A map that is cut into smaller squares only where there is much to see, so a phone finds the trees on its screen without looking at all of them.**

![Quadtree](docs/images/structure.svg)

A quadtree: a map cut into squares, with small squares only where there is much to see. Quad means four.

The whole map is one square with room for four trees. When a fifth one comes, the square is split into four quarters, and each tree moves to its own quarter. A quarter that gets too full is split in the same way. When there are only four trees left in a split square, they move back together.

To find the trees on a part of the map, leave out every square that does not touch that part.

The side of the map is a power of two, so that it can be halved again and again. One place holds one tree, so a square of 2 by 2 is never too full, and that is where the splitting ends.

Written recursively, one call for each row of squares.

## The example

Finding every tree in a park on a map, zooming in. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Which trees are on the screen? | the map of a park is 16 wide and 16 high, and has ten trees: Oak 2,3, Ash 12,4, Elm 5,13, Fir 10,11, Yew 3,1, Lime 1,2, Pine 6,2, Birch 2,1, Maple 13,14, Beech 5,6 |
| One square, until it is full | a square has room for four trees, so at first the whole park is one square: [Oak Ash Elm Fir] |
| Small squares only where it is crowded | with all ten trees: (([Oak Yew Lime Birch] [Pine] - [Beech]) [Ash] [Elm] [Fir Maple]) |
| Zooming in | zoomed out, there is one number for each quarter: 6, 1, 1, 2 |
| Two trees are cut down | without Pine and Lime the south-west has four trees left, and they fit in one square again |
| Good days and bad days | 1,000 trees all over a map of 1,024 by 1,024 make 713 squares in 7 rows |

- **[The story, step by step](docs/quadtree-v2-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
./gradlew run         # the demo
./gradlew test        # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `at` | The tree at a place, or null. Average O(log n), worst O(log s) for a map with a side of s. |
| `insert` | Adds a tree. Average O(log n), worst O(log s). |
| `remove` | Takes the tree at a place away. Average O(log n), worst O(log s). |

The demo measures it, and prints:

```text
finding one of them by its place: best 5, average 5.6, worst 7 squares opened
all trees on a screen of 100 by 100: best 8, average 19.9, worst 32
only the number of trees on it: best 8, average 17.7, worst 28
find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s
trees on a screen: best O(1), average the few squares that the screen touches, worst all squares
space: average O(n), worst O(n log s), when crowded places need many rows of squares
```

Operations here are written recursively. Every call that waits also takes a place on the call stack, and that is part of the space they need.

## The operations in code

### `at`

```java
/** The tree at a place, or null. Average O(log n), worst O(log s) for a map with a side of s. */
public Tree at(int x, int y) {
    return at(root, x, y);
}
```

From [RecursiveQuadtree.java](src/main/java/com/jk/explore/quadtreerecursive/RecursiveQuadtree.java).

### `insert`

```java
/** Adds a tree. Average O(log n), worst O(log s). @return false if there is one in the same place */
public boolean insert(Tree tree) {
    if (tree.x() < 0 || tree.x() >= root.side || tree.y() < 0 || tree.y() >= root.side) {
        throw new IllegalArgumentException(tree.x() + "," + tree.y() + " is not on the map");
    }
    if (at(tree.x(), tree.y()) != null) {
        return false;
    }
    insert(root, tree);
    return true;
}
```

From [RecursiveQuadtree.java](src/main/java/com/jk/explore/quadtreerecursive/RecursiveQuadtree.java).

### `remove`

```java
/** Takes the tree at a place away. Average O(log n), worst O(log s). @return false if there is none */
public boolean remove(int x, int y) {
    Tree gone = at(x, y);
    if (gone == null) {
        return false;
    }
    remove(root, gone);
    return true;
}
```

From [RecursiveQuadtree.java](src/main/java/com/jk/explore/quadtreerecursive/RecursiveQuadtree.java).

### The functions they use

```java
/** @param side the width and the height of the map, a power of two */
public RecursiveQuadtree(int side) {
    if (side < 1 || side > 1 << MOST_ROWS || Integer.bitCount(side) != 1) {
        throw new IllegalArgumentException("the side of the map must be a power of two, not " + side);
    }
    root = new Square(0, 0, side);
}
```

```java
/** Puts the last tree of the square in the place of the one that goes. */
private static void takeOut(Square square, Tree gone) {
    int i = 0;
    while (square.trees[i] != gone) {
        i++;
    }
    square.trees[i] = square.trees[--square.count];
    square.trees[square.count] = null;
}
```

```java
/** Makes four quarters, and moves each tree to its own. */
void split() {
    int half = side / 2;
    quarters = new Square[] {
        new Square(x, y, half), new Square(x + half, y, half),
        new Square(x, y + half, half), new Square(x + half, y + half, half),
    };
    for (Tree tree : trees) {
        quarterAt(tree.x(), tree.y()).add(tree);
    }
    trees = null;
}
```

## The files

| File | What is in it |
| --- | --- |
| [Area.java](src/main/java/com/jk/explore/quadtreerecursive/Area.java) | A part of the map, such as the part on a screen. |
| [Costs.java](src/main/java/com/jk/explore/quadtreerecursive/Costs.java) | Sums up costs the demo has measured, and prints numbers the same way on every machine. |
| [Lines.java](src/main/java/com/jk/explore/quadtreerecursive/Lines.java) | The demo's printed lines, kept in one `StringBuilder` so the tests can check them. |
| [Mixed.java](src/main/java/com/jk/explore/quadtreerecursive/Mixed.java) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [RecursiveQuadtree.java](src/main/java/com/jk/explore/quadtreerecursive/RecursiveQuadtree.java) | A quadtree: a map cut into squares, with small squares only where there is much to see. |
| [RecursiveQuadtreeDemo.java](src/main/java/com/jk/explore/quadtreerecursive/RecursiveQuadtreeDemo.java) | Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. |
| [Square.java](src/main/java/com/jk/explore/quadtreerecursive/Square.java) | A square of the map. |
| [StepCounter.java](src/main/java/com/jk/explore/quadtreerecursive/StepCounter.java) | Counts what an operation on the map costs, so the demo prints real numbers instead of claims. |
| [Tree.java](src/main/java/com/jk/explore/quadtreerecursive/Tree.java) | A tree in the park: its name, and its place on the map. |
| [DemoRunsTest.java](src/test/java/com/jk/explore/quadtreerecursive/DemoRunsTest.java) | The numbers the demo prints, and that the README, video and animation quote, are checked here. |
| [RecursiveQuadtreeTest.java](src/test/java/com/jk/explore/quadtreerecursive/RecursiveQuadtreeTest.java) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [16-quadtree-v1](../16-quadtree-v1) | with loops, for one type of element |
| **16-quadtree-v2** | recursively, for one type of element (this project) |

---

Trees. Before this: [k-d Tree](../../trees/15-k-d-tree-v1) · Next: [Binary Heap](../../heaps/01-binary-heap-v1) · [All projects](../../index.md)
