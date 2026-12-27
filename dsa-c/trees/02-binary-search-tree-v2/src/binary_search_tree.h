/**
 * A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.
 *
 * Comparing a key with one node says which side it must be on, so a search goes down one path and never
 * looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys arrive in a
 * mixed order, but n when they arrive sorted, because then every key goes to the same side.
 *
 * Each side of a node is a smaller search tree, so every operation is written recursively: compare, then
 * do the same in the left or the right part.
 */
#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

struct node {
    int key;
    struct node *left;
    struct node *right;
};

typedef struct {
    struct node *root;
    int size;
} BinarySearchTree;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(int key, void *context);

void   create(BinarySearchTree *tree);
void   destroy(BinarySearchTree *tree);
int    contains(const BinarySearchTree *tree, int key);
Status insert(BinarySearchTree *tree, int key);
Status delete_key(BinarySearchTree *tree, int key);
Status min_key(const BinarySearchTree *tree, int *key);
Status max_key(const BinarySearchTree *tree, int *key);
void   in_order(const BinarySearchTree *tree, VisitFn visit, void *context);

#endif
