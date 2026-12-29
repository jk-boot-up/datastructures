# Interval Tree in C++

**The calendar of a meeting room: is it free, or does a new meeting clash with another?**

![Interval Tree](docs/images/structure.svg)

An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree.

The latest end is what makes it quick. When everything in a part has ended before the time in question, that whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at 10 do not clash.

This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a red-black tree can be added; a turned node works out its latest end again.

Written with loops. Each node knows the node above it, so a loop can also go back up.

The type of the starts and ends needs only <.

## The example

Which meetings clash with this one?. The demo follows this one example from beginning to end:

| What happens | What we see |
| --- | --- |
| Is the room free? | a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock |
| In order of the start | so keep them in a search tree, with earlier starts to the left and later ones to the right |
| Whole parts left out | 12-13: free, after looking at 3 meetings of 6 |
| Everybody to be asked | 10-14 clashes with 8-11, 11-12, 13-14 |
| A meeting called off | without 15-18, the latest ends above it are earlier: ((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -)) |
| Times of our own | whole hours are not enough, so a struct with hours and minutes takes their place |
| Good days and bad days | 1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at |

- **[The story, step by step](docs/interval-tree-v3-explained.md)**, with a picture for each step and what the demo prints
- **[The animation](docs/animation.html)**, with a narration that can be switched off, and a light, a medium and a dark theme. Open it from a copy of the repository on your computer.

## Run it

```bash
make run              # the demo
make test             # the tests, which also check what the demo prints
```

## What it costs: best, average and worst case

| Operation | What it does, and its cost in time and space |
| --- | --- |
| `insert` | Adds an interval. False if the same one was there. Average O(log n), worst O(n). |
| `remove` | Takes an interval out. False if it was not there. Average O(log n), worst O(n). |
| `any_clash` | Some interval that clashes with this one, or nullptr when the time is free. Average O(log n), worst O(n). |
| `clashes` | Visits all intervals that clash with this one, in order. Average O(k x log n) for k of them, worst O(n). |

The demo measures it, and prints:

```text
1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at
1,000 meetings booked from first to last: best 1, average 500.5, worst 1000 meetings looked at
one clash: best O(1), average O(log n), worst O(n); the same for insert and remove
all clashes: average O(k x log n) for k of them, worst O(n)
the turns of an AVL tree would keep it low, and make the worst case O(log n)
space: O(n), one node for each meeting
```

## The operations in code

### `insert`

```cpp
/** Adds an interval. False if the same one was there. Average O(log n), worst O(n). */
bool insert(const K &start, const K &end) {
    check(start, end);
    Node *above = nullptr;
    Node **place = &top;
    while (*place != nullptr) {
        above = *place;
        if (is_before(start, end, above->start, above->end)) {
            place = &above->left;
        } else if (is_before(above->start, above->end, start, end)) {
            place = &above->right;
        } else {
            return false;
        }
    }
    *place = new Node{start, end, end, nullptr, nullptr, above};
    tidy_from(above);
    count++;
    return true;
}
```

From [interval_tree.hpp](src/interval_tree.hpp).

### `remove`

```cpp
/** Takes an interval out. False if it was not there. Average O(log n), worst O(n). */
bool remove(const K &start, const K &end) {
    Node *node = top;
    while (node != nullptr) {
        if (is_before(start, end, node->start, node->end)) {
            node = node->left;
        } else if (is_before(node->start, node->end, start, end)) {
            node = node->right;
        } else {
            break;
        }
    }
    if (node == nullptr) {
        return false;
    }
    if (node->left != nullptr && node->right != nullptr) {      /* two sides: the next interval takes this place */
        Node *next = node->right;
        while (next->left != nullptr) {
            next = next->left;
        }
        node->start = next->start;
        node->end = next->end;
        node = next;
    }
    Node *below = node->left == nullptr ? node->right : node->left;
    Node *above = node->above;
    if (below != nullptr) {
        below->above = above;
    }
    (above == nullptr ? top : above->left == node ? above->left : above->right) = below;
    delete node;
    tidy_from(above);
    count--;
    return true;
}
```

From [interval_tree.hpp](src/interval_tree.hpp).

### `any_clash`

```cpp
/** Some interval that clashes with this one, or nullptr when the time is free. Average O(log n), worst O(n). */
const Node *any_clash(const K &start, const K &end) const {
    check(start, end);
    const Node *node = top;
    while (node != nullptr && !clash(node, start, end)) {
        /* Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right. */
        node = ends_after(node->left, start) ? node->left : node->right;
    }
    return node;
}
```

From [interval_tree.hpp](src/interval_tree.hpp).

### `clashes`

```cpp
/** Visits all intervals that clash with this one, in order. Average O(k x log n) for k of them, worst O(n). */
void clashes(const K &start, const K &end, Visit visit, void *context) const {
    check(start, end);
    const Node *node = ends_after(top, start) ? first(top, start) : nullptr;
    while (node != nullptr && node->start < end) {
        if (clash(node, start, end)) {
            visit(node->start, node->end, context);
        }
        if (ends_after(node->right, start)) {
            node = first(node->right, start);
        } else {                            /* up, until we come from the left */
            while (node->above != nullptr && node == node->above->right) {
                node = node->above;
            }
            node = node->above;
        }
    }
}
```

From [interval_tree.hpp](src/interval_tree.hpp).

### The functions they use

```cpp
/** Deletes every node with a loop: left nodes are turned up to the top until the top has only a right one. */
~IntervalTree() {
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
/** Works out a node's latest end from its own and those of the two nodes below it. */
static void tidy(Node *node) {
    node->latest = node->end;
    if (ends_after(node->left, node->latest)) {
        node->latest = node->left->latest;
    }
    if (ends_after(node->right, node->latest)) {
        node->latest = node->right->latest;
    }
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.cpp](src/costs.cpp) | Sums up costs the demo has measured. |
| [costs.hpp](src/costs.hpp) | Sums up costs the demo has measured. |
| [demo.cpp](src/demo.cpp) | Follows the calendar of one meeting room: is it free, and if not, which meetings clash? |
| [interval_tree.hpp](src/interval_tree.hpp) | An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree. |
| [mixed.cpp](src/mixed.cpp) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.hpp](src/mixed.hpp) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.cpp](tests/check.cpp) | The test harness's counters, and main: runs the tests and reports. |
| [check.hpp](tests/check.hpp) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_interval_tree.cpp](tests/test_interval_tree.cpp) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [14-interval-tree-v1](../14-interval-tree-v1) | with loops, for one type of element |
| [14-interval-tree-v2](../14-interval-tree-v2) | recursively, for one type of element |
| **14-interval-tree-v3** | with loops, for any type of element (this project) |
| [14-interval-tree-v4](../14-interval-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Fenwick Tree](../../trees/13-fenwick-tree) · Next: [k-d Tree](../../trees/15-k-d-tree-v1) · [All projects](../../index.md)
