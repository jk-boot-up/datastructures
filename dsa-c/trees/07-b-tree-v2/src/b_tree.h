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

/** Several keys in order, and a node below on each side of every key. */
struct node {
    int count;
    int *keys;
    struct node **below;            /* below[i] is on the left of keys[i]; NULL in the lowest row */
};

typedef struct {
    struct node *root;
    int size;
    int most;
} BTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(int key, void *context);

Status create(BTree *tree, int most);
void   destroy(BTree *tree);
int    height(const BTree *tree);
int    contains(const BTree *tree, int key);
Status insert(BTree *tree, int key);
Status delete_key(BTree *tree, int key);
void   in_order(const BTree *tree, VisitFn visit, void *context);

#endif
