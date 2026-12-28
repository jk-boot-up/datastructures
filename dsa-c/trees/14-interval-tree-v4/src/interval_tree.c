/** The interval tree's operations, written recursively. */
#include "interval_tree.h"

#include <stdlib.h>

void create(IntervalTree *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->compare = compare;
}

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

static int compare(const IntervalTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** By start, and by end when the starts are equal. */
static int order(const IntervalTree *tree, const void *start, const void *end, const struct node *node) {
    int c = compare(tree, start, node->start);
    return c != 0 ? c : compare(tree, end, node->end);
}

static int ends_after(const IntervalTree *tree, const struct node *node, const void *time) {
    return node != NULL && compare(tree, node->latest, time) > 0;
}

static int clash(const IntervalTree *tree, const struct node *node, const void *start, const void *end) {
    return compare(tree, node->start, end) < 0 && compare(tree, start, node->end) < 0;
}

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

static struct node *new_node(const void *start, const void *end) {
    struct node *node = calloc(1, sizeof *node);
    if (node != NULL) {
        node->start = start;
        node->end = end;
        node->latest = end;
    }
    return node;
}

static Status insert_below(IntervalTree *tree, struct node **place, const void *start, const void *end) {
    struct node *node = *place;
    if (node == NULL) {                         /* base case: an empty place takes the new node */
        *place = new_node(start, end);
        return *place == NULL ? STATUS_NO_MEMORY : STATUS_OK;
    }
    int c = order(tree, start, end, node);
    if (c == 0) {
        return STATUS_ALREADY_IN;
    }
    Status status = insert_below(tree, c < 0 ? &node->left : &node->right, start, end);
    tidy(tree, node);
    return status;
}

static Status delete_below(IntervalTree *tree, struct node **place, const void *start, const void *end) {
    struct node *node = *place;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    Status status = STATUS_OK;
    int c = order(tree, start, end, node);
    if (c != 0) {
        status = delete_below(tree, c < 0 ? &node->left : &node->right, start, end);
    } else if (node->left == NULL || node->right == NULL) {
        *place = node->left == NULL ? node->right : node->left;
        free(node);
        return STATUS_OK;
    } else {                                    /* two sides: the next interval takes this place */
        const struct node *next = node->right;
        while (next->left != NULL) {
            next = next->left;
        }
        node->start = next->start;
        node->end = next->end;
        delete_below(tree, &node->right, node->start, node->end);
    }
    tidy(tree, node);
    return status;
}

static const struct node *clash_below(const IntervalTree *tree, const struct node *node, const void *start, const void *end) {
    if (node == NULL || clash(tree, node, start, end)) {
        return node;
    }
    /* Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right. */
    return clash_below(tree, ends_after(tree, node->left, start) ? node->left : node->right, start, end);
}

static void clashes_below(const IntervalTree *tree, const struct node *node, const void *start, const void *end, VisitFn visit, void *context) {
    if (!ends_after(tree, node, start)) {       /* base case: everything here has ended by then */
        return;
    }
    clashes_below(tree, node->left, start, end, visit, context);
    if (compare(tree, node->start, end) < 0) {
        if (clash(tree, node, start, end)) {
            visit(node->start, node->end, context);
        }
        clashes_below(tree, node->right, start, end, visit, context);
    }
}

/** Adds an interval. Average O(log n), worst O(n). */
Status insert(IntervalTree *tree, const void *start, const void *end) {
    if (compare(tree, start, end) >= 0) {
        return STATUS_BAD_INTERVAL;
    }
    Status status = insert_below(tree, &tree->root, start, end);
    tree->size += status == STATUS_OK;
    return status;
}

/** Takes an interval out. Average O(log n), worst O(n). */
Status delete_interval(IntervalTree *tree, const void *start, const void *end) {
    Status status = delete_below(tree, &tree->root, start, end);
    tree->size -= status == STATUS_OK;
    return status;
}

/** Average O(log n), worst O(n). */
const struct node *any_clash(const IntervalTree *tree, const void *start, const void *end) {
    return clash_below(tree, tree->root, start, end);
}

/** Average O(k x log n) for k clashes, worst O(n). */
void clashes(const IntervalTree *tree, const void *start, const void *end, VisitFn visit, void *context) {
    clashes_below(tree, tree->root, start, end, visit, context);
}
