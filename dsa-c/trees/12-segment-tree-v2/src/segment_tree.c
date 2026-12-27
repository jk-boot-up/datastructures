/** The segment tree's operations, written recursively. */
#include "segment_tree.h"

#include <limits.h>
#include <stdlib.h>

/** What a place without a value holds: it changes no answer. */
static const struct node NOTHING = {0, INT_MIN};

/** Works a node out from the two below it. */
static struct node combined(struct node a, struct node b) {
    return (struct node) {a.sum + b.sum, a.largest > b.largest ? a.largest : b.largest};
}

static void build(SegmentTree *tree, int node, const int *values) {
    if (node >= tree->leaves) {                 /* base case: the lowest row holds the values themselves */
        int i = node - tree->leaves;
        tree->nodes[node] = i < tree->size ? (struct node) {values[i], values[i]} : NOTHING;
        return;
    }
    build(tree, 2 * node, values);
    build(tree, 2 * node + 1, values);
    tree->nodes[node] = combined(tree->nodes[2 * node], tree->nodes[2 * node + 1]);
}

static void set_below(struct node *nodes, int node, int first, int last, int i, int value) {
    if (first == last) {
        nodes[node] = (struct node) {value, value};
        return;
    }
    int middle = (first + last) / 2;
    if (i <= middle) {
        set_below(nodes, 2 * node, first, middle, i, value);
    } else {
        set_below(nodes, 2 * node + 1, middle + 1, last, i, value);
    }
    nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
}

/** The part of the answer that lies below a node, which covers the places from first to last. */
static struct node stretch_below(const struct node *nodes, int node, int first, int last, int from, int to) {
    if (from <= first && last <= to) {          /* base case: all of it is wanted, and its answer is ready */
        return nodes[node];
    }
    if (last < from || to < first) {            /* base case: nothing below this node is wanted */
        return NOTHING;
    }
    int middle = (first + last) / 2;
    return combined(stretch_below(nodes, 2 * node, first, middle, from, to),
                    stretch_below(nodes, 2 * node + 1, middle + 1, last, from, to));
}

static struct node stretch(const SegmentTree *tree, int from, int to) {
    return stretch_below(tree->nodes, 1, 0, tree->leaves - 1, from, to);
}

Status create(SegmentTree *tree, const int *values, int size) {
    *tree = (SegmentTree) {0};
    if (size <= 0) {
        return STATUS_NO_VALUES;
    }
    int leaves = 1;
    while (leaves < size) {
        leaves *= 2;
    }
    struct node *nodes = calloc(2 * (size_t) leaves, sizeof *nodes);
    if (nodes == NULL) {
        return STATUS_NO_MEMORY;
    }
    *tree = (SegmentTree) {nodes, size, leaves};
    build(tree, 1, values);
    return STATUS_OK;
}

void destroy(SegmentTree *tree) {
    free(tree->nodes);
    *tree = (SegmentTree) {0};
}

static int is_inside(const SegmentTree *tree, int from, int to) {
    return 0 <= from && from <= to && to < tree->size;
}

Status set(SegmentTree *tree, int i, int value) {
    if (!is_inside(tree, i, i)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    set_below(tree->nodes, 1, 0, tree->leaves - 1, i, value);
    return STATUS_OK;
}

Status sum(const SegmentTree *tree, int from, int to, long long *out) {
    if (!is_inside(tree, from, to)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    *out = stretch(tree, from, to).sum;
    return STATUS_OK;
}

Status largest(const SegmentTree *tree, int from, int to, int *out) {
    if (!is_inside(tree, from, to)) {
        return STATUS_OUT_OF_BOUNDS;
    }
    *out = stretch(tree, from, to).largest;
    return STATUS_OK;
}
