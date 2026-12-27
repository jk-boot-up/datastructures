/**
 * A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.
 *
 * Every key draws a random number when it arrives. Smaller keys are to the left and larger to the right, as in
 * any search tree, and a node with a higher number is above one with a lower number. Those two rules leave only
 * one possible shape, the one a plain search tree would have if the keys had arrived in the order of their
 * numbers. That is a random order, so the tree is low, about 2 x ln(n) steps for a search on average, whatever
 * order the keys really arrived in.
 *
 * Insertion splits a part in two, the smaller and the larger keys, and deletion merges two parts.
 * Both are written recursively, one call for each row.
 */
#ifndef TREAP_H
#define TREAP_H

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

struct node {
    int key;
    int draw;                       /* the number drawn: no node below this one has a higher one */
    struct node *left;
    struct node *right;
};

typedef struct {
    struct node *root;
    int size;
    unsigned random;
} Treap;

/** Called with each key of a walk, in order. context is whatever the caller passed in. */
typedef void (*VisitFn)(int key, void *context);

void   create(Treap *tree);
void   destroy(Treap *tree);
int    contains(const Treap *tree, int key);
Status insert(Treap *tree, int key);
Status insert_with_draw(Treap *tree, int key, int draw);     /* with a number that the caller has drawn */
Status delete_key(Treap *tree, int key);
void   in_order(Treap *tree, VisitFn visit, void *context);

#endif
