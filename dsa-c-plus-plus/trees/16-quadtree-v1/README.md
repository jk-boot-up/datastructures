# Quadtree in C++

**A map that is cut into smaller squares only where there is much to see, so a phone finds the trees on its screen without looking at all of them.**

![Quadtree](docs/images/structure.svg)

A quadtree: a map cut into squares, with small squares only where there is much to see. Quad means four.

The whole map is one square with room for four trees. When a fifth one comes, the square is split into four quarters, and each tree moves to its own quarter. A quarter that gets too full is split in the same way. When there are only four trees left in a split square, they move back together.

To find the trees on a part of the map, leave out every square that does not touch that part.

The side of the map is a power of two, so that it can be halved again and again. One place holds one tree, so a square of 2 by 2 is never too full, and that is where the splitting ends, after at most 30 rows.

Written with loops. The squares left for later wait in a vector.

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
| `at` | The tree at a place, or nullptr. Good until the next change. Average O(log n), worst O(log s) for a map with a side of s. |
| `insert` | Adds a tree. False if there is one in the same place. Throws std::out_of_range if the place is not on the map. Average O(log n), worst O(log s). |
| `remove` | Takes the tree at a place away. False if there is none. Average O(log n), worst O(log s). |

The demo measures it, and prints:

```text
finding one of them by its place: best 5, average 5.6, worst 7 squares opened
all trees on a screen of 100 by 100: best 8, average 19.9, worst 32 squares opened
only the number of trees on it: best 8, average 17.7, worst 28 squares opened
find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s
trees on a screen: best O(1), average the few squares that the screen touches, worst all squares
space: average O(n), worst O(n log s), when crowded places need many rows of squares
```

## The operations in code

### `at`

```cpp
const Tree *Quadtree::at(int x, int y) const {
    const Square *square = &top;
    while (square->is_split()) {
        square = &square->quarters[quarter_of(*square, x, y)];
    }
    return find_here(*square, x, y);
}
```

From [quadtree.cpp](src/quadtree.cpp).

### `insert`

```cpp
bool Quadtree::insert(const Tree &tree) {
    if (tree.x < 0 || tree.x >= top.side || tree.y < 0 || tree.y >= top.side) {
        throw std::out_of_range("the place is not on the map");
    }
    if (at(tree.x, tree.y) != nullptr) {
        return false;
    }
    Square *square = &top;
    while (square->is_split() || square->count == Square::ROOM) {
        if (!square->is_split()) {
            split(*square);
        }
        square->count++;
        square = &square->quarters[quarter_of(*square, tree.x, tree.y)];
    }
    add(*square, tree);
    return true;
}
```

From [quadtree.cpp](src/quadtree.cpp).

### `remove`

```cpp
bool Quadtree::remove(int x, int y) {
    if (at(x, y) == nullptr) {
        return false;
    }
    Square *square = &top, *roomy = nullptr;    /* roomy is the largest square that has few enough trees now */
    while (square->is_split()) {
        square->count--;
        if (roomy == nullptr && square->count <= Square::ROOM) {
            roomy = square;
        }
        square = &square->quarters[quarter_of(*square, x, y)];
    }
    take_out(*square, x, y);
    if (roomy != nullptr) {
        gather(*roomy);
    }
    return true;
}
```

From [quadtree.cpp](src/quadtree.cpp).

### The functions they use

```cpp
/** The quadtree's operations, written with loops. */
#include "quadtree.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

static Square checked(int side) {
    if (side < 1 || side > 1 << 30 || (side & (side - 1)) != 0) {
        throw std::invalid_argument("the side of the map must be a power of two");
    }
    return {0, 0, side};
}
```

```cpp
/** Makes four quarters, and moves each tree to its own. */
static void split(Square &square) {
    int x = square.x, y = square.y, half = square.side / 2;
    square.quarters = {{x, y, half}, {x + half, y, half}, {x, y + half, half}, {x + half, y + half, half}};
    for (Tree &tree : square.trees) {
        size_t quarter = quarter_of(square, tree.x, tree.y);
        add(square.quarters[quarter], std::move(tree));
    }
    square.trees.clear();
}
```

```cpp
/** Puts the last tree of the square in the place of the one that goes. */
static void take_out(Square &square, int x, int y) {
    size_t i = 0;
    while (square.trees[i].x != x || square.trees[i].y != y) {
        i++;
    }
    std::swap(square.trees[i], square.trees.back());
    square.trees.pop_back();
    square.count--;
}
```

```cpp
/** Moves the trees of all quarters back into the square itself. */
static void gather(Square &square) {
    std::vector<Square> quarters = std::move(square.quarters);
    square.quarters.clear();
    square.count = 0;
    std::vector<const Square *> waiting;
    for (size_t i = 4; i-- > 0; ) {
        waiting.push_back(&quarters[i]);
    }
    while (!waiting.empty()) {
        const Square *part = waiting.back();
        waiting.pop_back();
        if (part->is_split()) {
            push(*part, waiting);
        }
        for (const Tree &tree : part->trees) {
            add(square, tree);
        }
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [quadtree.cpp](src/quadtree.cpp) | The quadtree's operations, written with loops. |
| [quadtree.hpp](src/quadtree.hpp) | A quadtree: a map cut into squares, with small squares only where there is much to see. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_quadtree.cpp](tests/test_quadtree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **16-quadtree-v1** | with loops, for one type of element (this project) |
| [16-quadtree-v2](../16-quadtree-v2) | recursively, for one type of element |

---

Trees. Before this: [k-d Tree](../../trees/15-k-d-tree-v1) · Next: [Binary Heap](../../heaps/01-binary-heap-v1) · [All projects](../../index.md)
