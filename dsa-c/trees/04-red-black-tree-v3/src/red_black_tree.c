/** The red-black tree's operations, written with loops and a remembered path. */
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

/** More rows than any tree with an int number of keys can have. */
enum { MOST_ROWS = 64 };

/** The pointers followed on the way down, from the root's to the last, and which way was taken after each. */
typedef struct {
    struct node **places[MOST_ROWS];
    int went_left[MOST_ROWS];
    int length;
} Path;

static void add(Path *path, struct node **place, int left) {
    path->places[path->length] = place;
    path->went_left[path->length++] = left;
}

/** The address of the pointer to the key's node, or of the NULL where the key belongs. */
static struct node **find(RedBlackTree *tree, const void *key, Path *path) {
    struct node **place = &tree->root;
    int c;
    path->length = 0;
    while (*place != NULL && (c = compare(tree, key, (*place)->key)) != 0) {
        add(path, place, c < 0);
        place = c < 0 ? &(*place)->left : &(*place)->right;
    }
    return place;
}

/** Best O(1), average and worst O(log n). */
int contains(const RedBlackTree *tree, const void *key) {
    const struct node *node = tree->root;
    int c;
    while (node != NULL && (c = compare(tree, key, node->key)) != 0) {
        node = c < 0 ? node->left : node->right;
    }
    return node != NULL;
}

/** Insertion: a red node where the search ends, then the path is put right. O(log n). */
Status insert(RedBlackTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    Status status = put(tree, place, key);
    while (status == STATUS_OK && path.length > 0) {
        separate_reds(path.places[--path.length]);
    }
    blacken_root(tree);
    return status;
}

/**
 * Deletion: a node with two sides takes the next larger key, whose old node is freed instead. Then the path is
 * put right if a black node was lost. O(log n).
 */
Status delete_key(RedBlackTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    struct node *node = *place;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (node->left != NULL && node->right != NULL) {
        add(&path, place, 0);
        place = &node->right;
        while ((*place)->left != NULL) {
            add(&path, place, 1);
            place = &(*place)->left;
        }
        node->key = (*place)->key;
    }
    int black_missing = take_out(tree, place);
    while (black_missing && path.length > 0) {
        path.length--;
        black_missing = restore_black(path.places[path.length], path.went_left[path.length]);
    }
    blacken_root(tree);
    return STATUS_OK;
}

/** Every key in order: left side, key, right side. O(n). */
void in_order(const RedBlackTree *tree, VisitFn visit, void *context) {
    const struct node *waiting[MOST_ROWS], *node = tree->root;
    int n = 0;
    while (node != NULL || n > 0) {
        for (; node != NULL; node = node->left) {
            waiting[n++] = node;
        }
        node = waiting[--n];
        visit(node->key, context);
        node = node->right;
    }
}
