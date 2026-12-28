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

static int has(const struct area *area, const struct tree *tree) {
    return area->from_x <= tree->x && tree->x <= area->to_x && area->from_y <= tree->y && tree->y <= area->to_y;
}

int misses(const struct area *area, const struct square *square) {
    return square->x + square->side <= area->from_x || area->to_x < square->x
        || square->y + square->side <= area->from_y || area->to_y < square->y;
}

int covers(const struct area *area, const struct square *square) {
    return area->from_x <= square->x && square->x + square->side - 1 <= area->to_x
        && area->from_y <= square->y && square->y + square->side - 1 <= area->to_y;
}

/** The quarter that a place is in. */
static struct square *quarter_at(const struct square *square, int x, int y) {
    int half = square->side / 2;
    return &square->quarters[(x < square->x + half ? 0 : 1) + (y < square->y + half ? 0 : 2)];
}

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

static Status find_here(const struct square *square, int x, int y, const struct tree **out) {
    for (int i = 0; i < square->count; i++) {
        if (square->trees[i].x == x && square->trees[i].y == y) {
            *out = &square->trees[i];
            return STATUS_OK;
        }
    }
    return STATUS_NOT_FOUND;
}

/** Puts the last tree of the square in the place of the one that goes. */
static void take_out(struct square *square, int x, int y) {
    int i = 0;
    while (square->trees[i].x != x || square->trees[i].y != y) {
        i++;
    }
    square->trees[i] = square->trees[--square->count];
}

static void visit_here(const struct square *square, const struct area *area, VisitFn visit, void *context) {
    for (int i = 0; i < square->count; i++) {
        if (has(area, &square->trees[i])) {
            visit(&square->trees[i], context);
        }
    }
}

static int count_here(const struct square *square, const struct area *area) {
    int found = 0;
    for (int i = 0; i < square->count; i++) {
        found += has(area, &square->trees[i]);
    }
    return found;
}

/** Lets the quarters of a square wait, the first one on top. Returns how many are waiting now. */
static int push(const struct square *square, const struct square **waiting, int n) {
    for (int i = 3; i >= 0; i--) {
        waiting[n++] = &square->quarters[i];
    }
    return n;
}

/** Opening a square takes one away from those that wait and adds four, so three more for each row. */
enum { MOST_WAITING = 3 * MOST_ROWS + 1 };

/** Frees the quarters of a square, and all those below them. */
static void free_quarters(struct square *square) {
    struct square *waiting[MOST_WAITING];
    int n = 0;
    if (square->quarters != NULL) {
        waiting[n++] = square->quarters;
    }
    while (n > 0) {
        struct square *four = waiting[--n];
        for (int i = 0; i < 4; i++) {
            if (four[i].quarters != NULL) {
                waiting[n++] = four[i].quarters;
            }
        }
        free(four);
    }
    square->quarters = NULL;
}

void destroy(Quadtree *map) {
    free_quarters(&map->root);
    map->root.count = 0;
}

Status find(const Quadtree *map, int x, int y, const struct tree **out) {
    const struct square *square = &map->root;
    while (square->quarters != NULL) {
        square = quarter_at(square, x, y);
    }
    return find_here(square, x, y, out);
}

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

/** Copies the trees of all quarters back into the square itself. */
static void gather(struct square *square) {
    const struct square *waiting[MOST_WAITING];
    int n = push(square, waiting, 0), found = 0;
    while (n > 0) {
        const struct square *part = waiting[--n];
        if (part->quarters != NULL) {
            n = push(part, waiting, n);
            continue;
        }
        for (int i = 0; i < part->count; i++) {
            square->trees[found++] = part->trees[i];
        }
    }
    free_quarters(square);
}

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

void inside(const Quadtree *map, struct area area, VisitFn visit, void *context) {
    const struct square *waiting[MOST_WAITING] = {&map->root};
    int n = 1;
    while (n > 0) {
        const struct square *square = waiting[--n];
        if (misses(&area, square)) {
            continue;
        }
        if (square->quarters != NULL) {
            n = push(square, waiting, n);
        } else {
            visit_here(square, &area, visit, context);
        }
    }
}

int count_inside(const Quadtree *map, struct area area) {
    const struct square *waiting[MOST_WAITING] = {&map->root};
    int n = 1, found = 0;
    while (n > 0) {
        const struct square *square = waiting[--n];
        if (misses(&area, square)) {
            continue;
        }
        if (covers(&area, square)) {
            found += square->count;
        } else if (square->quarters != NULL) {
            n = push(square, waiting, n);
        } else {
            found += count_here(square, &area);
        }
    }
    return found;
}
