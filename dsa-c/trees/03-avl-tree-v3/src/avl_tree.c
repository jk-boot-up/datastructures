/** The AVL tree's operations, written with loops and a remembered path. */
#include "avl_tree.h"

#include <stdlib.h>

void create(AvlTree *tree, CompareFn compare) {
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

void destroy(AvlTree *tree) {
    free_part(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

static int compare(const AvlTree *tree, const void *a, const void *b) {
    return tree->compare(a, b);
}

static int rows(const struct node *node) {
    return node == NULL ? 0 : node->height;
}

/** The number of rows. O(1), since every node knows its own. */
int height(const AvlTree *tree) {
    return rows(tree->root);
}

static void measure(struct node *node) {
    int left = rows(node->left), right = rows(node->right);
    node->height = 1 + (left > right ? left : right);
}

/** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
static void turn_right(struct node **place) {
    struct node *down = *place, *up = down->left;
    down->left = up->right;
    up->right = down;
    measure(down);
    measure(up);
    *place = up;
}

/** The right node comes up, and the top node goes down on its left. */
static void turn_left(struct node **place) {
    struct node *down = *place, *up = down->right;
    down->right = up->left;
    up->left = down;
    measure(down);
    measure(up);
    *place = up;
}

/** Makes a part even again when one side is two rows higher than the other. O(1). */
static void make_even(struct node **place) {
    struct node *node = *place;
    int difference = rows(node->left) - rows(node->right);
    if (difference > 1) {
        if (rows(node->left->left) < rows(node->left->right)) {
            turn_left(&node->left);             /* the extra row is on the inside: turn it outside first */
        }
        turn_right(place);
    } else if (difference < -1) {
        if (rows(node->right->right) < rows(node->right->left)) {
            turn_right(&node->right);
        }
        turn_left(place);
    } else {
        measure(node);
    }
}

/** Puts a new node in an empty place. */
static Status put(AvlTree *tree, struct node **place, const void *key) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    *node = (struct node) {key, NULL, NULL, 1};
    *place = node;
    tree->size++;
    return STATUS_OK;
}

/** Frees a node that has at most one side, and puts that side in its place. */
static void take_out(AvlTree *tree, struct node **place) {
    struct node *gone = *place;
    *place = gone->left != NULL ? gone->left : gone->right;
    free(gone);
    tree->size--;
}

/** More rows than any tree with an int number of keys can have. */
enum { MOST_ROWS = 48 };

/** The pointers followed on the way down, from the root's to the last. */
typedef struct {
    struct node **places[MOST_ROWS];
    int length;
} Path;

/** The address of the pointer to the key's node, or of the NULL where the key belongs. */
static struct node **find(AvlTree *tree, const void *key, Path *path) {
    struct node **place = &tree->root;
    int c;
    path->length = 0;
    while (*place != NULL && (c = compare(tree, key, (*place)->key)) != 0) {
        path->places[path->length++] = place;
        place = c < 0 ? &(*place)->left : &(*place)->right;
    }
    return place;
}

/** Follows a path back up, making each node on it even. */
static void back_up(Path *path) {
    while (path->length > 0) {
        make_even(path->places[--path->length]);
    }
}

/** Best O(1), average and worst O(log n). */
int contains(const AvlTree *tree, const void *key) {
    const struct node *node = tree->root;
    int c;
    while (node != NULL && (c = compare(tree, key, node->key)) != 0) {
        node = c < 0 ? node->left : node->right;
    }
    return node != NULL;
}

/** Insertion: as in any search tree, then the path is checked. O(log n). */
Status insert(AvlTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    if (*place != NULL) {
        return STATUS_ALREADY_IN;
    }
    Status status = put(tree, place, key);
    back_up(&path);
    return status;
}

/**
 * Deletion: as in any search tree, a node with two sides takes the next larger key, whose old node is freed
 * instead. Then the path is checked. O(log n).
 */
Status delete_key(AvlTree *tree, const void *key) {
    Path path;
    struct node **place = find(tree, key, &path);
    struct node *node = *place;
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (node->left != NULL && node->right != NULL) {
        path.places[path.length++] = place;
        place = &node->right;
        while ((*place)->left != NULL) {
            path.places[path.length++] = place;
            place = &(*place)->left;
        }
        node->key = (*place)->key;
    }
    take_out(tree, place);
    back_up(&path);
    return STATUS_OK;
}

/** Every key in order: left side, key, right side. O(n). */
void in_order(const AvlTree *tree, VisitFn visit, void *context) {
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
