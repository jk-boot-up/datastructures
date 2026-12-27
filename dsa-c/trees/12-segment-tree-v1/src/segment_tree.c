/** The segment tree's operations, written with loops. */
#include "segment_tree.h"

#include <limits.h>
#include <stdlib.h>

/** What a place without a value holds: it changes no answer. */
static const struct node NOTHING = {0, INT_MIN};

/** Works a node out from the two below it. */
static struct node combined(struct node a, struct node b) {
    return (struct node) {a.sum + b.sum, a.largest > b.largest ? a.largest : b.largest};
}

static struct node stretch(const SegmentTree *tree, int from, int to) {
    struct node answer = NOTHING;
    int left = tree->leaves + from, right = tree->leaves + to;
    while (left <= right) {
        if (left % 2 == 1) {                    /* the node above also covers a value before the first */
            answer = combined(answer, tree->nodes[left++]);
        }
        if (right % 2 == 0) {                   /* the node above also covers a value after the last */
            answer = combined(answer, tree->nodes[right--]);
        }
        left /= 2;
        right /= 2;
    }
    return answer;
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
    for (int i = 0; i < leaves; i++) {          /* the lowest row holds the values themselves */
        nodes[leaves + i] = i < size ? (struct node) {values[i], values[i]} : NOTHING;
    }
    for (int node = leaves - 1; node >= 1; node--) {
        nodes[node] = combined(nodes[2 * node], nodes[2 * node + 1]);
    }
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
    int node = tree->leaves + i;
    tree->nodes[node] = (struct node) {value, value};
    for (node /= 2; node >= 1; node /= 2) {
        tree->nodes[node] = combined(tree->nodes[2 * node], tree->nodes[2 * node + 1]);
    }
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
