/** The interval tree's operations, written with loops. */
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

static void tidy_from(const IntervalTree *tree, struct node *node) {
    for (; node != NULL; node = node->above) {
        tidy(tree, node);
    }
}

/** The first node of a part, leaving out all that has ended by the start. */
static const struct node *first(const IntervalTree *tree, const struct node *node, const void *start) {
    while (ends_after(tree, node->left, start)) {
        node = node->left;
    }
    return node;
}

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

/** Average O(log n), worst O(n). */
const struct node *any_clash(const IntervalTree *tree, const void *start, const void *end) {
    const struct node *node = tree->root;
    while (node != NULL && !clash(tree, node, start, end)) {
        /* Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right. */
        node = ends_after(tree, node->left, start) ? node->left : node->right;
    }
    return node;
}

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
