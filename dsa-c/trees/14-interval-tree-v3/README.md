# Interval Tree in C

**The calendar of a meeting room: is it free, or does a new meeting clash with another?**

![Interval Tree](docs/images/structure.svg)

An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree.

The latest end is what makes it quick. When everything in a part has ended before the time in question, that whole part can be left out. An interval does not include its end, so one that ends at 10 and one that starts at 10 do not clash.

This tree does not balance itself, so intervals that arrive in order make a line. The turns of an AVL tree or a red-black tree can be added; a turned node works out its latest end again.

Written with loops. Each node knows the node above it, so a loop can also go back up.

The tree stores the addresses of the starts and ends, which the caller keeps, and orders them with the caller's comparison function.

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
| `insert` | Adds an interval. Average O(log n), worst O(n). |
| `delete_interval` | Takes an interval out. Average O(log n), worst O(n). |
| `any_clash` | Average O(log n), worst O(n). |
| `clashes` | Average O(k x log n) for k clashes, worst O(n). |

The demo measures it, and prints:

```text
1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at
1,000 meetings booked from first to last: best 1, average 500.5, worst 1000 meetings looked at
one clash: best O(1), average O(log n), worst O(n); the same for insert and delete
all clashes: average O(k x log n) for k of them, worst O(n)
the turns of an AVL tree would keep it low, and make the worst case O(log n)
space: O(n), one node for each meeting
```

## The operations in code

### `insert`

```c
/** Adds an interval. Average O(log n), worst O(n). */
Status insert(IntervalTree *tree, const void *start, const void *end) {
    if (compare(tree, start, end) >= 0) {
        return STATUS_BAD_INTERVAL;
    }
    struct node *above = NULL;
    struct node **place = &tree->root;
    while (*place != NULL) {
        above = *place;
        int c = order(tree, start, end, above);
        if (c == 0) {
            return STATUS_ALREADY_IN;
        }
        place = c < 0 ? &above->left : &above->right;
    }
    struct node *fresh = new_node(start, end);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->above = above;
    *place = fresh;
    tidy_from(tree, above);
    tree->size++;
    return STATUS_OK;
}
```

From [interval_tree.c](src/interval_tree.c).

### `delete_interval`

```c
/** Takes an interval out. Average O(log n), worst O(n). */
Status delete_interval(IntervalTree *tree, const void *start, const void *end) {
    struct node *node = tree->root;
    int c;
    while (node != NULL && (c = order(tree, start, end, node)) != 0) {
        node = c < 0 ? node->left : node->right;
    }
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (node->left != NULL && node->right != NULL) {        /* two sides: the next interval takes this place */
        struct node *next = node->right;
        while (next->left != NULL) {
            next = next->left;
        }
        node->start = next->start;
        node->end = next->end;
        node = next;
    }
    struct node *below = node->left == NULL ? node->right : node->left;
    struct node *above = node->above;
    if (below != NULL) {
        below->above = above;
    }
    if (above == NULL) {
        tree->root = below;
    } else if (above->left == node) {
        above->left = below;
    } else {
        above->right = below;
    }
    free(node);
    tidy_from(tree, above);
    tree->size--;
    return STATUS_OK;
}
```

From [interval_tree.c](src/interval_tree.c).

### `any_clash`

```c
/** Average O(log n), worst O(n). */
const struct node *any_clash(const IntervalTree *tree, const void *start, const void *end) {
    const struct node *node = tree->root;
    while (node != NULL && !clash(tree, node, start, end)) {
        /* Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right. */
        node = ends_after(tree, node->left, start) ? node->left : node->right;
    }
    return node;
}
```

From [interval_tree.c](src/interval_tree.c).

### `clashes`

```c
/** Average O(k x log n) for k clashes, worst O(n). */
void clashes(const IntervalTree *tree, const void *start, const void *end, VisitFn visit, void *context) {
    const struct node *node = ends_after(tree, tree->root, start) ? first(tree, tree->root, start) : NULL;
    while (node != NULL && compare(tree, node->start, end) < 0) {
        if (clash(tree, node, start, end)) {
            visit(node->start, node->end, context);
        }
        if (ends_after(tree, node->right, start)) {
            node = first(tree, node->right, start);
        } else {                                /* up, until we come from the left */
            while (node->above != NULL && node == node->above->right) {
                node = node->above;
            }
            node = node->above;
        }
    }
}
```

From [interval_tree.c](src/interval_tree.c).

### The functions they use

```c
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(IntervalTree *tree) {
    struct node *top = tree->root;
    while (top != NULL) {
        if (top->left != NULL) {
            struct node *left = top->left;
            top->left = left->right;
            left->right = top;
            top = left;
        } else {
            struct node *right = top->right;
            free(top);
            top = right;
        }
    }
    tree->root = NULL;
    tree->size = 0;
}
```

```c
/** By start, and by end when the starts are equal. */
static int order(const IntervalTree *tree, const void *start, const void *end, const struct node *node) {
    int c = compare(tree, start, node->start);
    return c != 0 ? c : compare(tree, end, node->end);
}
```

```c
/** Works out a node's latest end from its own and those of the two nodes below it. */
static void tidy(const IntervalTree *tree, struct node *node) {
    node->latest = node->end;
    if (ends_after(tree, node->left, node->latest)) {
        node->latest = node->left->latest;
    }
    if (ends_after(tree, node->right, node->latest)) {
        node->latest = node->right->latest;
    }
}
```

```c
/** The first node of a part, leaving out all that has ended by the start. */
static const struct node *first(const IntervalTree *tree, const struct node *node, const void *start) {
    while (ends_after(tree, node->left, start)) {
        node = node->left;
    }
    return node;
}
```

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows the calendar of one meeting room: is it free, and if not, which meetings clash? |
| [interval_tree.c](src/interval_tree.c) | The interval tree's operations, written with loops. |
| [interval_tree.h](src/interval_tree.h) | An interval tree: a search tree ordered by the start of each interval, where every node also knows the latest end in its part of the tree. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_interval_tree.c](tests/test_interval_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| [14-interval-tree-v1](../14-interval-tree-v1) | with loops, for one type of element |
| [14-interval-tree-v2](../14-interval-tree-v2) | recursively, for one type of element |
| **14-interval-tree-v3** | with loops, for any type of element (this project) |
| [14-interval-tree-v4](../14-interval-tree-v4) | recursively, for any type of element |

---

Trees. Before this: [Fenwick Tree](../../trees/13-fenwick-tree) · Next: [k-d Tree](../../trees/15-k-d-tree-v1) · [All projects](../../index.md)
