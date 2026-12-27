/**
 * A B-tree: a search tree whose nodes hold many keys each, like the drawers of a library catalogue.
 *
 * When it is slow to reach a node and quick to look through it, as on a disk, a tree should have few rows and
 * wide nodes. Here a node holds up to most keys in order, and between any two of them is the way down to the
 * keys that lie between those two.
 *
 * A full node is split in two, and its middle key goes up. So the tree grows at the top, and all its lowest
 * nodes are always in the same row. Every node but the top one is kept nearly half full or more, so there are
 * never more than about log2(n) / log2(most / 2) rows.
 *
 * Written recursively, with one call for each row. A node is made ready before going down into it, so nothing
 * has to be put right on the way back.
 *
 * The tree stores the addresses of the keys, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef B_TREE_H
#define B_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY,
    STATUS_BAD_SIZE                 /* most must be an odd number, 3 or more */
} Status;

/** Below 0, 0 or above 0 when key a comes before, equals or comes after key b. */
typedef int (*CompareFn)(const void *a, const void *b);

/** Several keys in order, and a node below on each side of every key. */
struct node {
    int count;
    const void **keys;
    struct node **below;            /* below[i] is on the left of keys[i]; NULL in the lowest row */
};

typedef struct {
    struct node *root;
    int size;
    int most;
    CompareFn compare;
} BTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(const void *key, void *context);

Status create(BTree *tree, int most, CompareFn compare);
void   destroy(BTree *tree);
int    height(const BTree *tree);
int    contains(const BTree *tree, const void *key);
Status insert(BTree *tree, const void *key);
Status delete_key(BTree *tree, const void *key);
void   in_order(const BTree *tree, VisitFn visit, void *context);

#endif
