/**
 * A splay tree: a binary search tree that brings every key it is asked for to the top.
 *
 * Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up by turning
 * the nodes on its path two at a time, which also brings everything else on that path to about half its depth.
 * One search can still take n steps, but m searches together never take more than about m x log2(n), because a
 * long path is cut in half by using it.
 *
 * Written recursively: bring the key to the top of the part two rows down, then turn it up twice. One call
 * handles two rows, and since the tree may be n rows high, the call stack can overflow.
 *
 * The tree stores the addresses of the keys, which the caller keeps.
 */
#ifndef SPLAY_TREE_H
#define SPLAY_TREE_H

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
};

typedef struct {
    struct node *root;
    int size;
    CompareFn compare;
} SplayTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *key, void *context);

void   create(SplayTree *tree, CompareFn compare);
void   destroy(SplayTree *tree);
int    contains(SplayTree *tree, const void *key);       /* not a const tree: even a search changes it */
Status insert(SplayTree *tree, const void *key);
Status delete_key(SplayTree *tree, const void *key);
void   in_order(SplayTree *tree, VisitFn visit, void *context);

#endif
