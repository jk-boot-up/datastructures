/**
 * A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.
 *
 * Two rules hold at all times. A red node never has a red node directly below it. And every way down from the
 * root to an empty place passes the same number of black nodes. The shortest way possible is all black, and
 * the longest has a red node after every black one, so no way is more than twice as long as another, and the
 * tree never has more than 2 x log2(n + 1) rows.
 *
 * Insertion adds a red node, which can only break the first rule. Deleting a black node breaks the second.
 * Both are put right on the way back up, by changing colours and by turning a part.
 * Written with loops, the path down must be remembered, so that it can be followed back up.
 *
 * The tree stores the addresses of the keys, which the caller keeps.
 */
#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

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
    int red;                        /* 1 for red, 0 for black */
};

typedef struct {
    struct node *root;
    int size;
    CompareFn compare;
} RedBlackTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *key, void *context);

void   create(RedBlackTree *tree, CompareFn compare);
void   destroy(RedBlackTree *tree);
int    contains(const RedBlackTree *tree, const void *key);
Status insert(RedBlackTree *tree, const void *key);
Status delete_key(RedBlackTree *tree, const void *key);
void   in_order(const RedBlackTree *tree, VisitFn visit, void *context);

#endif
