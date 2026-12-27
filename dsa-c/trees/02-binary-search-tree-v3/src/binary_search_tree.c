/** The search tree's operations. */
#include "binary_search_tree.h"

#include <stdlib.h>

void create(BinarySearchTree *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->compare = compare;
}

/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(BinarySearchTree *tree) {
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

static int compare(const BinarySearchTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

/** The address of the pointer to the key's node, or of the NULL where the key belongs. */
static struct node **find(const BinarySearchTree *tree, struct node **place, const void *key) {
    int c;
    while (*place != NULL && (c = compare(tree, key, (*place)->key)) != 0) {
        place = c < 0 ? &(*place)->left : &(*place)->right;
    }
    return place;
}

static struct node **smallest(struct node **place) {
    while ((*place)->left != NULL) {
        place = &(*place)->left;
    }
    return place;
}

/** Best O(1), average O(log n), worst O(n). */
int contains(const BinarySearchTree *tree, const void *key) {
    struct node *root = tree->root;
    return *find(tree, &root, key) != NULL;
}

/** Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). */
Status insert(BinarySearchTree *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL};
    *place = node;
    tree->size++;
    return STATUS_OK;
}

/**
 * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes the next
 * larger key, the smallest on its right, and that key's old node is freed instead. Average O(log n), worst O(n).
 */
Status delete_key(BinarySearchTree *tree, const void *key) {
    struct node **place = find(tree, &tree->root, key);
    struct node *gone = *place;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (gone->left != NULL && gone->right != NULL) {
        place = smallest(&gone->right);
        gone->key = (*place)->key;
        gone = *place;
    }
    *place = gone->left != NULL ? gone->left : gone->right;
    free(gone);
    tree->size--;
    return STATUS_OK;
}

/** The smallest key: as far left as possible. O(height). */
Status min_key(const BinarySearchTree *tree, const void **key) {
    const struct node *node = tree->root;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    while (node->left != NULL) {
        node = node->left;
    }
    *key = node->key;
    return STATUS_OK;
}

/** The largest key: as far right as possible. O(height). */
Status max_key(const BinarySearchTree *tree, const void **key) {
    const struct node *node = tree->root;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    while (node->right != NULL) {
        node = node->right;
    }
    *key = node->key;
    return STATUS_OK;
}

/**
 * Every key in order: left side, key, right side. While a node has a left side, that side's largest node is made
 * to point back at it. The walk comes back along that pointer and takes it away again, so it needs no stack. O(n).
 */
void in_order(const BinarySearchTree *tree, VisitFn visit, void *context) {
    struct node *node = tree->root;
    while (node != NULL) {
        if (node->left != NULL) {
            struct node *back = node->left;
            while (back->right != NULL && back->right != node) {
                back = back->right;
            }
            if (back->right == NULL) {
                back->right = node;
                node = node->left;
                continue;
            }
            back->right = NULL;
        }
        visit(node->key, context);
        node = node->right;
    }
}
