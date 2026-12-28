/** The quadtree's operations, written recursively. */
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

/** Frees the quarters of a square, and all those below them. */
static void free_quarters(struct square *square) {
    if (square->quarters == NULL) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        free_quarters(&square->quarters[i]);
    }
    free(square->quarters);
    square->quarters = NULL;
}

void destroy(Quadtree *map) {
    free_quarters(&map->root);
    map->root.count = 0;
}

static Status find_below(const struct square *square, int x, int y, const struct tree **out) {
    if (square->quarters == NULL) {             /* base case: a square that is not split */
        return find_here(square, x, y, out);
    }
    return find_below(quarter_at(square, x, y), x, y, out);
}

Status find(const Quadtree *map, int x, int y, const struct tree **out) {
    return find_below(&map->root, x, y, out);
}

static Status insert_below(struct square *square, struct tree tree) {
    if (square->quarters == NULL && square->count < ROOM) {         /* base case: there is room */
        square->trees[square->count++] = tree;
        return STATUS_OK;
    }
    if (square->quarters == NULL && split(square) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    Status status = insert_below(quarter_at(square, tree.x, tree.y), tree);
    square->count += status == STATUS_OK;
    return status;
}

Status insert(Quadtree *map, struct tree tree) {
    const struct tree *there = NULL;
    if (tree.x < 0 || tree.x >= map->root.side || tree.y < 0 || tree.y >= map->root.side) {
        return STATUS_NOT_ON_MAP;
    }
    if (find(map, tree.x, tree.y, &there) == STATUS_OK) {
        return STATUS_ALREADY_IN;
    }
    return insert_below(&map->root, tree);
}

static void delete_below(struct square *square, int x, int y) {
    if (square->quarters == NULL) {             /* base case: the square that holds the tree */
        take_out(square, x, y);
        return;
    }
    delete_below(quarter_at(square, x, y), x, y);
    square->count--;
    if (square->count <= ROOM) {                /* few enough for one square again */
        int n = 0;
        for (int i = 0; i < 4; i++) {           /* the quarters did the same before, so none of them is split */
            for (int j = 0; j < square->quarters[i].count; j++) {
                square->trees[n++] = square->quarters[i].trees[j];
            }
        }
        free_quarters(square);
    }
}

Status delete(Quadtree *map, int x, int y) {
    const struct tree *there = NULL;
    if (find(map, x, y, &there) != STATUS_OK) {
        return STATUS_NOT_FOUND;
    }
    delete_below(&map->root, x, y);
    return STATUS_OK;
}

static void visit_inside(const struct square *square, const struct area *area, VisitFn visit, void *context) {
    if (misses(area, square)) {
        return;
    }
    if (square->quarters == NULL) {
        visit_here(square, area, visit, context);
        return;
    }
    for (int i = 0; i < 4; i++) {
        visit_inside(&square->quarters[i], area, visit, context);
    }
}

void inside(const Quadtree *map, struct area area, VisitFn visit, void *context) {
    visit_inside(&map->root, &area, visit, context);
}

static int count_below(const struct square *square, const struct area *area) {
    if (misses(area, square)) {
        return 0;
    }
    if (covers(area, square)) {
        return square->count;
    }
    if (square->quarters == NULL) {
        return count_here(square, area);
    }
    int found = 0;
    for (int i = 0; i < 4; i++) {
        found += count_below(&square->quarters[i], area);
    }
    return found;
}

int count_inside(const Quadtree *map, struct area area) {
    return count_below(&map->root, &area);
}
