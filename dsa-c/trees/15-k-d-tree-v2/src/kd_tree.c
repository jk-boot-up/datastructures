/** The k-d tree's operations, written recursively. */
#include "kd_tree.h"

#include <stdlib.h>

void create(KdTree *tree) {
    *tree = (KdTree) {0};
}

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

/** By x, and by y when they are equal; or the other way round. */
static int order(const struct stop *a, const struct stop *b, int by_x) {
    int x = (a->x > b->x) - (a->x < b->x), y = (a->y > b->y) - (a->y < b->y);
    return by_x ? (x != 0 ? x : y) : (y != 0 ? y : x);
}

/** How far a place is from the line of a node; below 0 on the left side. */
static long long gap_to(const struct node *node, int x, int y) {
    return node->by_x ? (long long) x - node->stop.x : (long long) y - node->stop.y;
}

/** The distance multiplied by itself, which is enough to compare two distances. */
static long long distance(const struct node *node, int x, int y) {
    long long dx = (long long) x - node->stop.x, dy = (long long) y - node->stop.y;
    return dx * dx + dy * dy;
}

/** The part of a map with these edges, which are included. */
struct area {
    int from_x, to_x, from_y, to_y;
};

static int has(const struct area *area, const struct stop *stop) {
    return area->from_x <= stop->x && stop->x <= area->to_x && area->from_y <= stop->y && stop->y <= area->to_y;
}

static int reaches_left(const struct area *area, const struct node *node) {
    return node->by_x ? area->from_x <= node->stop.x : area->from_y <= node->stop.y;
}

static int reaches_right(const struct area *area, const struct node *node) {
    return node->by_x ? node->stop.x <= area->to_x : node->stop.y <= area->to_y;
}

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

/** Fills an empty place with a new node. */
static Status fill(KdTree *tree, struct node **place, struct stop stop, int by_x, int row) {
    struct node *node = calloc(1, sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->stop = stop;
    node->by_x = by_x;
    *place = node;
    tree->size++;
    tree->rows = row > tree->rows ? row : tree->rows;
    return STATUS_OK;
}

static Status insert_below(KdTree *tree, struct node **place, struct stop stop, int by_x, int row) {
    struct node *node = *place;
    if (node == NULL) {                         /* base case: an empty place takes the new node */
        return fill(tree, place, stop, by_x, row);
    }
    int side = order(&stop, &node->stop, by_x);
    if (side == 0) {
        return STATUS_ALREADY_IN;
    }
    return insert_below(tree, side < 0 ? &node->left : &node->right, stop, !by_x, row + 1);
}

Status insert(KdTree *tree, struct stop stop) {
    return insert_below(tree, &tree->root, stop, 1, 1);
}

static Status insert_part(KdTree *tree, struct stop *stops, int from, int to, int by_x) {
    if (from > to) {
        return STATUS_OK;
    }
    int middle = from + (to - from + 1) / 2;
    put_in_middle(stops, from, to, middle, by_x);
    if (insert(tree, stops[middle]) == STATUS_NO_MEMORY || insert_part(tree, stops, from, middle - 1, !by_x) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    return insert_part(tree, stops, middle + 1, to, !by_x);
}

Status insert_balanced(KdTree *tree, struct stop *stops, int n) {
    return insert_part(tree, stops, 0, n - 1, 1);
}

/** The nearest of the best stop so far and all those from this node on. */
static const struct node *nearest_below(const struct node *node, int x, int y, const struct node *best) {
    if (node == NULL) {
        return best;
    }
    if (best == NULL || distance(node, x, y) < distance(best, x, y)) {
        best = node;
    }
    long long gap = gap_to(node, x, y);
    best = nearest_below(gap < 0 ? node->left : node->right, x, y, best);
    if (gap * gap < distance(best, x, y)) {     /* the line is closer than the best stop */
        best = nearest_below(gap < 0 ? node->right : node->left, x, y, best);
    }
    return best;
}

Status nearest(const KdTree *tree, int x, int y, const struct stop **out) {
    const struct node *best = nearest_below(tree->root, x, y, NULL);
    if (best == NULL) {
        return STATUS_NOT_FOUND;
    }
    *out = &best->stop;
    return STATUS_OK;
}

static void visit_inside(const struct node *node, const struct area *area, VisitFn visit, void *context) {
    if (node == NULL) {
        return;
    }
    if (has(area, &node->stop)) {
        visit(&node->stop, context);
    }
    if (reaches_left(area, node)) {
        visit_inside(node->left, area, visit, context);
    }
    if (reaches_right(area, node)) {
        visit_inside(node->right, area, visit, context);
    }
}

Status inside(const KdTree *tree, int from_x, int to_x, int from_y, int to_y, VisitFn visit, void *context) {
    struct area area = {from_x, to_x, from_y, to_y};
    visit_inside(tree->root, &area, visit, context);
    return STATUS_OK;
}
