# K-D Tree in C

**The nearest bus stop: the map is cut in two again and again, so most of the stops need not be looked at.**

![K-D Tree](docs/images/structure.svg)

A k-d tree: a search tree for places, which have more than one number each. The k is how many numbers; here it is two, x and y.

The rows take turns. The top node divides the map by x, the nodes below it by y, the next ones by x again. To find the nearest stop, go to the side where you are standing, and look at the other side of a line only when the line is closer than the best stop so far.

Taking a stop out is awkward, because each node divides the map for all below it. Most programs build the tree again instead, and so this one has no deletion.

Written with loops. The sides left for later wait in an array, which needs one place for each row.

The tree copies each stop, but not the letters of its name, which the caller keeps.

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
| `insert` | Adds a stop. Average O(log n), worst O(n). |
| `insert_balanced` | Adds many stops, the middle one first, so that an empty tree gets as few rows as possible. O(n log n). It puts the stops of the array in another order, and passes over a place that is taken. |
| `nearest` | The stop nearest to a place. Average O(log n), worst O(n). |
| `inside` | Shows a visitor the stops inside a rectangle, its edges included. O(sqrt(n) + k) for k stops in a low tree. |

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

```c
Status insert(KdTree *tree, struct stop stop) {
    struct node **place = &tree->root;
    int by_x = 1, row = 1;
    for (; *place != NULL; by_x = !by_x, row++) {
        int side = order(&stop, &(*place)->stop, by_x);
        if (side == 0) {
            return STATUS_ALREADY_IN;
        }
        place = side < 0 ? &(*place)->left : &(*place)->right;
    }
    return fill(tree, place, stop, by_x, row);
}
```

From [kd_tree.c](src/kd_tree.c).

### `insert_balanced`

```c
Status insert_balanced(KdTree *tree, struct stop *stops, int n) {
    struct {
        int from, to, by_x;
    } parts[33] = {{0, n - 1, 1}};              /* parts still to do; each is half as long as the one before */
    int waiting = 1;
    while (waiting > 0) {
        waiting--;
        int from = parts[waiting].from, to = parts[waiting].to, by_x = parts[waiting].by_x;
        if (from > to) {
            continue;
        }
        int middle = from + (to - from + 1) / 2;
        put_in_middle(stops, from, to, middle, by_x);
        if (insert(tree, stops[middle]) == STATUS_NO_MEMORY) {
            return STATUS_NO_MEMORY;
        }
        parts[waiting].from = middle + 1;
        parts[waiting].to = to;
        parts[waiting++].by_x = !by_x;
        parts[waiting].from = from;
        parts[waiting].to = middle - 1;
        parts[waiting++].by_x = !by_x;
    }
    return STATUS_OK;
}
```

From [kd_tree.c](src/kd_tree.c).

### `nearest`

```c
Status nearest(const KdTree *tree, int x, int y, const struct stop **out) {
    if (tree->root == NULL) {
        return STATUS_NOT_FOUND;
    }
    struct side {
        const struct node *node;
        long long gap;
    } *others = malloc((size_t) tree->rows * sizeof *others);       /* the other sides of the lines, for later */
    if (others == NULL) {
        return STATUS_NO_MEMORY;
    }
    int waiting = 0;
    const struct node *best = tree->root, *node = tree->root;
    while (node != NULL) {
        if (distance(node, x, y) < distance(best, x, y)) {
            best = node;
        }
        long long gap = gap_to(node, x, y);
        others[waiting++] = (struct side) {gap < 0 ? node->right : node->left, gap};
        node = gap < 0 ? node->left : node->right;
        while (node == NULL && waiting > 0) {
            struct side side = others[--waiting];
            if (side.gap * side.gap < distance(best, x, y)) {       /* the line is closer than the best stop */
                node = side.node;
            }
        }
    }
    free(others);
    *out = &best->stop;
    return STATUS_OK;
}
```

From [kd_tree.c](src/kd_tree.c).

### `inside`

```c
Status inside(const KdTree *tree, int from_x, int to_x, int from_y, int to_y, VisitFn visit, void *context) {
    struct area area = {from_x, to_x, from_y, to_y};
    const struct node **parts = malloc(((size_t) tree->rows + 1) * sizeof *parts);
    if (parts == NULL) {
        return STATUS_NO_MEMORY;
    }
    int waiting = 0;
    parts[waiting++] = tree->root;
    while (waiting > 0) {
        const struct node *node = parts[--waiting];
        if (node == NULL) {
            continue;
        }
        if (has(&area, &node->stop)) {
            visit(&node->stop, context);
        }
        if (reaches_right(&area, node)) {
            parts[waiting++] = node->right;
        }
        if (reaches_left(&area, node)) {
            parts[waiting++] = node->left;
        }
    }
    free(parts);
    return STATUS_OK;
}
```

From [kd_tree.c](src/kd_tree.c).

### The functions they use

```c
/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(KdTree *tree) {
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
    create(tree);
}
```

```c
/** By x, and by y when they are equal; or the other way round. */
static int order(const struct stop *a, const struct stop *b, int by_x) {
    int x = (a->x > b->x) - (a->x < b->x), y = (a->y > b->y) - (a->y < b->y);
    return by_x ? (x != 0 ? x : y) : (y != 0 ? y : x);
}
```

```c
/** The distance multiplied by itself, which is enough to compare two distances. */
static long long distance(const struct node *node, int x, int y) {
    long long dx = (long long) x - node->stop.x, dy = (long long) y - node->stop.y;
    return dx * dx + dy * dy;
}
```

```c
/** Puts the stop that belongs in the middle there, with the smaller ones before it and the larger ones after it. */
static void put_in_middle(struct stop *stops, int from, int to, int middle, int by_x) {
    while (from < to) {
        struct stop pivot = stops[(from + to) / 2];
        int i = from, j = to;
        while (i <= j) {
            while (order(&stops[i], &pivot, by_x) < 0) {
                i++;
            }
            while (order(&stops[j], &pivot, by_x) > 0) {
                j--;
            }
            if (i <= j) {
                struct stop moved = stops[i];
                stops[i++] = stops[j];
                stops[j--] = moved;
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

## The files

| File | What is in it |
| --- | --- |
| [costs.c](src/costs.c) | Sums up costs the demo has measured. |
| [costs.h](src/costs.h) | Sums up costs the demo has measured. |
| [demo.c](src/demo.c) | Follows somebody in a town who wants to know the nearest bus stop. |
| [kd_tree.c](src/kd_tree.c) | The k-d tree's operations, written with loops. |
| [kd_tree.h](src/kd_tree.h) | A k-d tree: a search tree for places, which have more than one number each. |
| [mixed.c](src/mixed.c) | Shuffles: from the last place down, each number is swapped with one before it. |
| [mixed.h](src/mixed.h) | Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. |
| [check.c](tests/check.c) | The test harness's counters, and main: runs the tests and reports. |
| [check.h](tests/check.h) | A tiny test harness: |
| [expected-output.txt](tests/expected-output.txt) | What the demo has to print |
| [test_kd_tree.c](tests/test_kd_tree.c) | The tests: every behaviour of the structure, and its edge cases |

## The same structure, written in other ways

| Project | How it is written |
| --- | --- |
| **15-k-d-tree-v1** | with loops, for one type of element (this project) |
| [15-k-d-tree-v2](../15-k-d-tree-v2) | recursively, for one type of element |

---

Trees. Before this: [Interval Tree](../../trees/14-interval-tree-v1) · Next: [Quadtree](../../trees/16-quadtree-v1) · [All projects](../../index.md)
