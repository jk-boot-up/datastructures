/**
 * An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors,
 * Adelson-Velsky and Landis.
 *
 * At every node the left and right sides may differ in height by one row at most. An insertion or a deletion
 * can break that rule only on the path it took, so on the way back up each node on the path is checked, and
 * turned if one side has become two rows higher. The tree therefore never has more than about
 * 1.44 x log2(n) rows, whatever order the keys arrive in.
 *
 * Written recursively, the way back up costs nothing extra: each call checks its own node after the call
 * below it returns.
 *
 * The tree stores the addresses of the keys, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef AVL_TREE_H
#define AVL_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when key a comes before, equals or comes after key b. */
typedef int (*CompareFn)(const void *a, const void *b);

struct node {
    const void *key;
    struct node *left;
    struct node *right;
    int height;                     /* the rows from here down */
};

typedef struct {
    struct node *root;
    int size;
    CompareFn compare;
} AvlTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *key, void *context);

void   create(AvlTree *tree, CompareFn compare);
void   destroy(AvlTree *tree);
int    height(const AvlTree *tree);
int    contains(const AvlTree *tree, const void *key);
Status insert(AvlTree *tree, const void *key);
Status delete_key(AvlTree *tree, const void *key);
void   in_order(const AvlTree *tree, VisitFn visit, void *context);

#endif
