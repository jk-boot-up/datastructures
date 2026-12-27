/** The binary tree's walks, written recursively. */
#include "binary_tree.h"

#include <stdlib.h>

struct node *new_node(const void *data, struct node *left, struct node *right) {
    struct node *node = malloc(sizeof *node);
    if (node != NULL) {
        node->data = data;
        node->left = left;
        node->right = right;
    }
    return node;
}

/**
 * Frees every node. A loop in every version, since a tree too deep for recursion must still be freed: while
 * there is a left node, it is turned up to the top, until the top has only a right one.
 */
void destroy(struct node *root) {
    while (root != NULL) {
        if (root->left != NULL) {
            struct node *left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            struct node *right = root->right;
            free(root);
            root = right;
        }
    }
}

/** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
Status pre_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {                         /* base case: an empty part needs no work */
        visit(root->data, context);
        pre_order(root->left, visit, context);
        pre_order(root->right, visit, context);
    }
    return STATUS_OK;
}

/** In-order: everything on the left, then the node, then everything on its right. O(n). */
Status in_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {
        in_order(root->left, visit, context);
        visit(root->data, context);
        in_order(root->right, visit, context);
    }
    return STATUS_OK;
}

/** Post-order: everything on the left, everything on the right, and the node last. O(n). */
Status post_order(const struct node *root, VisitFn visit, void *context) {
    if (root != NULL) {
        post_order(root->left, visit, context);
        post_order(root->right, visit, context);
        visit(root->data, context);
    }
    return STATUS_OK;
}

/** Visits the nodes that are down rows below a node. */
static void visit_row(const struct node *node, int down, VisitFn visit, void *context) {
    if (node == NULL) {
        return;
    }
    if (down == 0) {
        visit(node->data, context);
        return;
    }
    visit_row(node->left, down - 1, visit, context);
    visit_row(node->right, down - 1, visit, context);
}

/** Level order: row by row from the root down. O(n) for a full tree, O(n x height) at worst. */
Status level_order(const struct node *root, VisitFn visit, void *context) {
    int rows = height(root);
    for (int row = 0; row < rows; row++) {
        visit_row(root, row, visit, context);
    }
    return STATUS_OK;
}

/** The number of nodes. O(n). */
int size(const struct node *root) {
    return root == NULL ? 0 : 1 + size(root->left) + size(root->right);
}

/** The number of rows. O(n). */
int height(const struct node *root) {
    if (root == NULL) {
        return 0;
    }
    int left = height(root->left), right = height(root->right);
    return 1 + (left > right ? left : right);
}

/** Search. Nothing says which way to go, so O(n). */
const struct node *find(const struct node *root, const void *data, EqualFn equal) {
    if (root == NULL || equal(root->data, data)) {
        return root;
    }
    const struct node *found = find(root->left, data, equal);
    return found != NULL ? found : find(root->right, data, equal);
}
