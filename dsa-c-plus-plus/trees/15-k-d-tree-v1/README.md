# K-D Tree in C++

**The nearest bus stop: the map is cut in two again and again, so most of the stops need not be looked at.**

![K-D Tree](docs/images/structure.svg)

A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers; here it is two, x and y.

The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x again. To find the nearest stop, go to the side where you are standing, and look at the other side of a line only when the line is closer than the best stop so far.

Taking a stop out is awkward, because each node divides the map for all below it. Most programs build the tree again instead, and so this one has no removal.

Written with loops. The sides left for later wait in a vector, which needs one place for each row.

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
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds a stop. False if there is one in the same place. Average O(log n), worst O(n). |
| `insert_balanced` | Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). |
| `nearest` | The stop nearest to a place, or nullptr when there are no stops. Average O(log n), worst O(n). |
| `inside` | The names of the stops inside a rectangle, its edges included, separated by commas. O(sqrt(n) + k) for k stops in a low tree. |

The demo measures it, and prints:

```text
1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at
1,000 stops on one straight road, added from end to end, in 1000 rows: best 2, average 501.5, worst 1000 stops looked at
nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)
insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)
space: O(n), one node for each stop, and while searching one waiting place for each row
```

## The operations in code

### `insert`

```cpp
bool KdTree::insert(const Stop &stop) {
    Node **place = &top;
    bool by_x = true;
    int row = 1;
    for (; *place != nullptr; by_x = !by_x, row++) {
        Node *node = *place;
        if (is_before(stop, node->stop, by_x)) {
            place = &node->left;
        } else if (is_before(node->stop, stop, by_x)) {
            place = &node->right;
        } else {
            return false;
        }
    }
    *place = new Node{stop, by_x};
    count++;
    height = std::max(height, row);
    return true;
}
```

From [kd_tree.cpp](src/kd_tree.cpp).

### `insert_balanced`

```cpp
void KdTree::insert_balanced(std::vector<Stop> stops) {
    struct Part {
        Stop *first, *last;                     /* last is just behind the part */
        bool by_x;
    };
    std::vector<Part> waiting = {{stops.data(), stops.data() + stops.size(), true}};
    while (!waiting.empty()) {
        Part part = waiting.back();
        waiting.pop_back();
        if (part.first == part.last) {
            continue;
        }
        Stop *middle = part.first + (part.last - part.first) / 2;
        std::nth_element(part.first, middle, part.last, [&part](const Stop &a, const Stop &b) { return is_before(a, b, part.by_x); });
        insert(*middle);
        waiting.push_back({middle + 1, part.last, !part.by_x});
        waiting.push_back({part.first, middle, !part.by_x});
    }
}
```

From [kd_tree.cpp](src/kd_tree.cpp).

### `nearest`

```cpp
const Stop *KdTree::nearest(int x, int y) const {
    struct Side {
        const Node *node;
        long long gap;
    };
    std::vector<Side> others;                   /* the other sides of the lines, for later */
    const Node *best = nullptr, *node = top;
    while (node != nullptr) {
        if (best == nullptr || distance(node, x, y) < distance(best, x, y)) {
            best = node;
        }
        long long gap = gap_to(node, x, y);
        others.push_back({gap < 0 ? node->right : node->left, gap});
        node = gap < 0 ? node->left : node->right;
        while (node == nullptr && !others.empty()) {
            Side side = others.back();
            others.pop_back();
            if (side.gap * side.gap < distance(best, x, y)) {       /* the line is closer than the best stop */
                node = side.node;
            }
        }
    }
    return best == nullptr ? nullptr : &best->stop;
}
```

From [kd_tree.cpp](src/kd_tree.cpp).

### `inside`

```cpp
std::string KdTree::inside(int from_x, int to_x, int from_y, int to_y) const {
    Area area = {from_x, to_x, from_y, to_y};
    std::string out;
    std::vector<const Node *> waiting = {top};
    while (!waiting.empty()) {
        const Node *node = waiting.back();
        waiting.pop_back();
        if (node == nullptr) {
            continue;
        }
        if (area.has(node->stop)) {
            list(node->stop, out);
        }
        if (area.reaches_right(node)) {
            waiting.push_back(node->right);
        }
        if (area.reaches_left(node)) {
            waiting.push_back(node->left);
        }
    }
    return out;
}
```

From [kd_tree.cpp](src/kd_tree.cpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
KdTree::~KdTree() {
    while (top != nullptr) {
        if (top->left != nullptr) {
            Node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            Node *right = top->right;
            delete top;
            top = right;
        }
    }
}
```

```cpp
/** By x, and by y when they are equal; or the other way round. */
static bool is_before(const Stop &a, const Stop &b, bool by_x) {
    if (by_x) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    }
    return a.y != b.y ? a.y < b.y : a.x < b.x;
}
```

```cpp
/** The distance multiplied by itself, which is enough to compare two distances. */
static long long distance(const Node *node, int x, int y) {
    long long dx = static_cast<long long>(x) - node->stop.x, dy = static_cast<long long>(y) - node->stop.y;
    return dx * dx + dy * dy;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows somebody in a town who wants to know the nearest bus stop. |
| [kd_tree.cpp](src/kd_tree.cpp) | The k-d tree's operations, written with loops. |
| [kd_tree.hpp](src/kd_tree.hpp) | A k-d tree: a search tree for places, which have more than one number each. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_kd_tree.cpp](tests/test_kd_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **15-k-d-tree-v1** | with loops, for one type of element (this project) |
| [15-k-d-tree-v2](../15-k-d-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Interval Tree](../../trees/14-interval-tree-v1) · Next: [Quadtree](../../trees/16-quadtree-v1) · [All projects](../../index.md)
