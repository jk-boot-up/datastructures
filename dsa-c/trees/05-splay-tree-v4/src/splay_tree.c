/** The splay tree's operations, with a recursive splay. */
#include "splay_tree.h"

#include <stdlib.h>

void create(SplayTree *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->compare = compare;
}

/** The left node comes up, and the top node goes down on its right. */
static struct node *turn_right(struct node *node) {
    struct node *up = node->left;
    node->left = up->right;
    up->right = node;
    return up;
}

/** The right node comes up, and the top node goes down on its left. */
static struct node *turn_left(struct node *node) {
    struct node *up = node->right;
    node->right = up->left;
    up->left = node;
    return up;
}

/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(SplayTree *tree) {
    struct node *top = tree->root;
    while (top != NULL) {
        if (top->left != NULL) {
            top = turn_right(top);
        } else {
            struct node *right = top->right;
            free(top);
            top = right;
        }
    }
    tree->root = NULL;
    tree->size = 0;
}

static int compare(const SplayTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** Brings a key, or the last one on the way to it, to the top of a part, and returns the new top. */
static struct node *splay(const SplayTree *tree, struct node *node, const void *key) {
    int c = node == NULL ? 0 : compare(tree, key, node->key);
    if (c < 0 && node->left != NULL) {
        struct node *left = node->left;
        int d = compare(tree, key, left->key);
        if (d < 0) {                            /* twice to the left: turn the top one first */
            left->left = splay(tree, left->left, key);
            node = turn_right(node);
        } else if (d > 0) {                     /* left, then right: turn the lower one first */
            left->right = splay(tree, left->right, key);
            if (left->right != NULL) {
                node->left = turn_left(left);
            }
        }
        return node->left == NULL ? node : turn_right(node);
    }
    if (c > 0 && node->right != NULL) {
        struct node *right = node->right;
        int d = compare(tree, key, right->key);
        if (d > 0) {
            right->right = splay(tree, right->right, key);
            node = turn_left(node);
        } else if (d < 0) {
            right->left = splay(tree, right->left, key);
            if (right->left != NULL) {
                node->right = turn_right(right);
            }
        }
        return node->right == NULL ? node : turn_left(node);
    }
    return node;
}

/** The key comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). */
int contains(SplayTree *tree, const void *key) {
    tree->root = splay(tree, tree->root, key);
    return tree->root != NULL && compare(tree, key, tree->root->key) == 0;
}

/** Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). */
Status insert(SplayTree *tree, const void *key) {
    if (contains(tree, key)) {
        return STATUS_ALREADY_IN;
    }
    struct node *node = malloc(sizeof *node), *top = tree->root;
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL};
    if (top != NULL && compare(tree, key, top->key) < 0) {
        node->left = top->left;
        node->right = top;
        top->left = NULL;
    } else if (top != NULL) {
        node->left = top;
        node->right = top->right;
        top->right = NULL;
    }
    tree->root = node;
    tree->size++;
    return STATUS_OK;
}

/** Deletion: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). */
Status delete_key(SplayTree *tree, const void *key) {
    if (!contains(tree, key)) {
        return STATUS_NOT_FOUND;
    }
    struct node *gone = tree->root;
    tree->root = splay(tree, gone->left, key);  /* the largest of the smaller keys, with nothing on its right */
    if (tree->root == NULL) {
        tree->root = gone->right;
    } else {
        tree->root->right = gone->right;
    }
    free(gone);
    tree->size--;
    return STATUS_OK;
}

static void walk(const struct node *node, VisitFn visit, void *context) {
    if (node != NULL) {
        walk(node->left, visit, context);
        visit(node->key, context);
        walk(node->right, visit, context);
    }
}

/** Every key in order: left side, key, right side. O(n). */
void in_order(SplayTree *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}
