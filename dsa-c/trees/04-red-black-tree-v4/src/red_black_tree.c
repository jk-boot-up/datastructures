/** The red-black tree's operations, written recursively. */
#include "red_black_tree.h"

#include <stdlib.h>

void create(RedBlackTree *tree, CompareFn compare) {
    tree->root = NULL;
    tree->size = 0;
    tree->compare = compare;
}

/** Recursive in every version: the tree is never high enough for that to matter. */
static void free_part(struct node *node) {
    if (node != NULL) {
        free_part(node->left);
        free_part(node->right);
        free(node);
    }
}

void destroy(RedBlackTree *tree) {
    free_part(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

static int compare(const RedBlackTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

static int is_red(const struct node *node) {
    return node != NULL && node->red;
}

static int has_red_below(const struct node *node) {
    return is_red(node->left) || is_red(node->right);
}

/** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
static void turn(struct node **place, int to_the_left) {
    struct node *down = *place, *up;
    if (to_the_left) {
        up = down->right;
        down->right = up->left;
        up->left = down;
    } else {
        up = down->left;
        down->left = up->right;
        up->right = down;
    }
    *place = up;
}

/** Puts a black node right when there are two reds in a row below it. O(1). */
static void separate_reds(struct node **place) {
    struct node *node = *place;
    int on_left = is_red(node->left) && has_red_below(node->left);
    int on_right = is_red(node->right) && has_red_below(node->right);
    if (node->red || (!on_left && !on_right)) {
        return;
    }
    if (is_red(node->left) && is_red(node->right)) {
        node->left->red = 0;                    /* the black moves down one row, to both sides */
        node->right->red = 0;
        node->red = 1;
        return;
    }
    if (on_left && is_red(node->left->right)) {
        turn(&node->left, 1);                   /* the second red is on the inside: turn it outside first */
    } else if (on_right && is_red(node->right->left)) {
        turn(&node->right, 0);
    }
    turn(place, on_right);
    (*place)->red = 0;
    node->red = 1;
}

/** Puts a new red node in an empty place. */
static Status put(RedBlackTree *tree, struct node **place, const void *key) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL, 1};
    *place = node;
    tree->size++;
    return STATUS_OK;
}

/** Frees a node that has at most one side, and puts that side in its place. True if a black node was lost. */
static int take_out(RedBlackTree *tree, struct node **place) {
    struct node *gone = *place;
    struct node *rest = gone->left != NULL ? gone->left : gone->right;
    int black_missing = !gone->red && rest == NULL;
    if (rest != NULL) {
        rest->red = 0;                          /* a single node on one side is always red: it becomes the lost black */
    }
    *place = rest;
    free(gone);
    tree->size--;
    return black_missing;
}

/**
 * One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1).
 * True if the whole part now has a black too few.
 */
static int restore_black(struct node **place, int on_left) {
    struct node *node = *place;
    struct node **other = on_left ? &node->right : &node->left;
    if ((*other)->red) {                        /* turn the red one up, so that the other side is black */
        (*other)->red = 0;
        node->red = 1;
        turn(place, on_left);
        return restore_black(on_left ? &(*place)->left : &(*place)->right, on_left);
    }
    if (!has_red_below(*other)) {               /* take a black from the other side too */
        (*other)->red = 1;
        int black_missing = !node->red;         /* a red top can turn black to make up for it */
        node->red = 0;
        return black_missing;
    }
    if (!is_red(on_left ? (*other)->right : (*other)->left)) {
        turn(other, !on_left);                  /* the red one is on the inside: turn it outside first */
    }
    turn(place, on_left);
    (*place)->red = node->red;
    (*place)->left->red = 0;
    (*place)->right->red = 0;
    return 0;
}

static void blacken_root(RedBlackTree *tree) {
    if (tree->root != NULL) {
        tree->root->red = 0;                    /* the same change on every way down, so the rules hold */
    }
}

static int is_in(const RedBlackTree *tree, const struct node *node, const void *key) {
    if (node == NULL) {                         /* base case: an empty part holds nothing */
        return 0;
    }
    int c = compare(tree, key, node->key);
    return c == 0 || is_in(tree, c < 0 ? node->left : node->right, key);
}

/** Best O(1), average and worst O(log n). */
int contains(const RedBlackTree *tree, const void *key) {
    return is_in(tree, tree->root, key);
}

static Status insert_below(RedBlackTree *tree, struct node **place, const void *key) {
    if (*place == NULL) {
        return put(tree, place, key);
    }
    int c = compare(tree, key, (*place)->key);
    if (c == 0) {
        return STATUS_ALREADY_IN;
    }
    Status status = insert_below(tree, c < 0 ? &(*place)->left : &(*place)->right, key);
    separate_reds(place);
    return status;
}

/** Insertion: a red node where the search ends, then the path is put right. O(log n). */
Status insert(RedBlackTree *tree, const void *key) {
    Status status = insert_below(tree, &tree->root, key);
    blacken_root(tree);
    return status;
}

/** Takes the smallest key out of a part that is not empty, and stores it in *key. True if a black is missing. */
static int delete_smallest(RedBlackTree *tree, struct node **place, const void **key) {
    if ((*place)->left == NULL) {
        *key = (*place)->key;
        return take_out(tree, place);
    }
    return delete_smallest(tree, &(*place)->left, key) && restore_black(place, 1);
}

/** Deletes below a place. True if the part now has a black too few. */
static int delete_below(RedBlackTree *tree, struct node **place, const void *key) {
    struct node *node = *place;
    if (node == NULL) {
        return 0;
    }
    int c = compare(tree, key, node->key);
    if (c != 0) {
        return delete_below(tree, c < 0 ? &node->left : &node->right, key) && restore_black(place, c < 0);
    }
    if (node->left == NULL || node->right == NULL) {
        return take_out(tree, place);
    }
    return delete_smallest(tree, &node->right, &node->key) && restore_black(place, 0);
}

/**
 * Deletion: a node with two sides takes the next larger key, whose old node is freed instead. Then the path is
 * put right if a black node was lost. O(log n).
 */
Status delete_key(RedBlackTree *tree, const void *key) {
    int before = tree->size;
    delete_below(tree, &tree->root, key);
    blacken_root(tree);
    return tree->size < before ? STATUS_OK : STATUS_NOT_FOUND;
}

static void walk(const struct node *node, VisitFn visit, void *context) {
    if (node != NULL) {
        walk(node->left, visit, context);
        visit(node->key, context);
        walk(node->right, visit, context);
    }
}

/** Every key in order: left side, key, right side. O(n). */
void in_order(const RedBlackTree *tree, VisitFn visit, void *context) {
    walk(tree->root, visit, context);
}
