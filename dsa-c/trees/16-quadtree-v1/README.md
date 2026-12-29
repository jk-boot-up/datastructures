# Quadtree in C

**A map that is cut into smaller squares only where there is much to see, so a phone finds the trees on its screen without looking at all of them.**

![Quadtree](docs/images/structure.svg)

A quadtree: a map cut into squares, with small squares only where there is much to see. Quad means four.

The whole map is one square with room for four trees. When a fifth one comes, the square is split into four quarters, and each tree moves to its own quarter. A quarter that gets too full is split in the same way. When there are only four trees left in a split square, they move back together.

To find the trees on a part of the map, leave out every square that does not touch that part.

The side of the map is a power of two, so that it can be halved again and again. One place holds one tree, so a square of 2 by 2 is never too full, and that is where the splitting ends.

Written with loops. The squares left for later wait in an array.

The map copies each tree, but not the letters of its name, which the caller keeps.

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

- **[The story, step by step](docs/quadtree-v1-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `find` | The tree at a place, good until the next change. Average O(log n), worst O(log s) for a map with a side of s. |
| `insert` | Adds a tree. Average O(log n), worst O(log s). |
| `delete` | Takes the tree at a place away. Average O(log n), worst O(log s). |

The demo measures it, and prints:

```text
finding one of them by its place: best 5, average 5.6, worst 7 squares opened
all trees on a screen of 100 by 100: best 8, average 19.9, worst 32 squares opened
only the number of trees on it: best 8, average 17.7, worst 28 squares opened
find, insert, delete: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s
trees on a screen: best O(1), average the few squares that the screen touches, worst all squares
space: average O(n), worst O(n log s), when crowded places need many rows of squares
```

## The operations in code

### `find`

```c
Status find(const Quadtree *map, int x, int y, const struct tree **out) {
    const struct square *square = &map->root;
    while (square->quarters != NULL) {
        square = quarter_at(square, x, y);
    }
    return find_here(square, x, y, out);
}
```

From [quadtree.c](src/quadtree.c).

### `insert`

```c
Status insert(Quadtree *map, struct tree tree) {
    const struct tree *there = NULL;
    if (tree.x < 0 || tree.x >= map->root.side || tree.y < 0 || tree.y >= map->root.side) {
        return STATUS_NOT_ON_MAP;
    }
    if (find(map, tree.x, tree.y, &there) == STATUS_OK) {
        return STATUS_ALREADY_IN;
    }
    struct square *square = &map->root;
    while (square->quarters != NULL || square->count == ROOM) {
        if (square->quarters == NULL && split(square) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
        square = quarter_at(square, tree.x, tree.y);
    }
    square->trees[square->count++] = tree;
    for (struct square *above = &map->root; above != square; above = quarter_at(above, tree.x, tree.y)) {
        above->count++;                         /* only now, when nothing can go wrong any more */
    }
    return STATUS_OK;
}
```

From [quadtree.c](src/quadtree.c).

### `delete`

```c
Status delete(Quadtree *map, int x, int y) {
    const struct tree *there = NULL;
    if (find(map, x, y, &there) != STATUS_OK) {
        return STATUS_NOT_FOUND;
    }
    struct square *square = &map->root, *roomy = NULL;      /* roomy is the largest square that has few enough trees now */
    while (square->quarters != NULL) {
        square->count--;
        if (roomy == NULL && square->count <= ROOM) {
            roomy = square;
        }
        square = quarter_at(square, x, y);
    }
    take_out(square, x, y);
    if (roomy != NULL) {
        gather(roomy);
    }
    return STATUS_OK;
}
```

From [quadtree.c](src/quadtree.c).

### The functions they use

```c
/** The quadtree's operations, written with loops. */
#include "quadtree.h"

#include <stdlib.h>

Status create(Quadtree *map, int side) {
    if (side < 1 || side > 1 << MOST_ROWS || (side & (side - 1)) != 0) {
        return STATUS_BAD_SIDE;
    }
    *map = (Quadtree) {.root = {.side = side}};
    return STATUS_OK;
}
```

```c
/** Makes four quarters, and copies each tree to its own. */
static Status split(struct square *square) {
    struct square *quarters = calloc(4, sizeof *quarters);
    if (quarters == NULL) {
        return STATUS_NO_MEMORY;
    }
    int half = square->side / 2;
    for (int i = 0; i < 4; i++) {
        quarters[i].x = square->x + i % 2 * half;
        quarters[i].y = square->y + i / 2 * half;
        quarters[i].side = half;
    }
    square->quarters = quarters;
    for (int i = 0; i < square->count; i++) {
        struct square *quarter = quarter_at(square, square->trees[i].x, square->trees[i].y);
        quarter->trees[quarter->count++] = square->trees[i];
    }
    return STATUS_OK;
}
```

```c
/** Puts the last tree of the square in the place of the one that goes. */
static void take_out(struct square *square, int x, int y) {
    int i = 0;
    while (square->trees[i].x != x || square->trees[i].y != y) {
        i++;
    }
    square->trees[i] = square->trees[--square->count];
}
```

```c
/** Lets the quarters of a square wait, the first one on top. Returns how many are waiting now. */
static int push(const struct square *square, const struct square **waiting, int n) {
    for (int i = 3; i >= 0; i--) {
        waiting[n++] = &square->quarters[i];
    }
    return n;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [quadtree.c](src/quadtree.c) | The quadtree's operations, written with loops. |
| [quadtree.h](src/quadtree.h) | A quadtree: a map cut into squares, with small squares only where there is much to see. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_quadtree.c](tests/test_quadtree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **16-quadtree-v1** | with loops, for one type of element (this project) |
| [16-quadtree-v2](../16-quadtree-v2) | recursively, for one type of element |

---

Trees. Before this: [k-d Tree](../../trees/15-k-d-tree-v1) · Next: [Binary Heap](../../heaps/01-binary-heap-v1) · [All projects](../../index.md)
