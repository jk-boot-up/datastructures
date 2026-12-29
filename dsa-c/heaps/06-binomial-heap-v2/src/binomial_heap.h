/**
 * A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.
 *
 * In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size
 * by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.
 *
 * To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and
 * carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick.
 * The adding is written recursively, one call for each size.
 */
#ifndef BINOMIAL_HEAP_H
#define BINOMIAL_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

struct node {
    int value;
    int size;                       /* the nodes in the tree that begins here: 1, 2, 4, 8, ... */
    struct node *below;             /* the first of the nodes below this one, the one with the largest tree */
    struct node *next;              /* the next node below the same one, or the next tree of the heap */
};

typedef struct {
    struct node *root;
    int size;
} BinomialHeap;

void   create(BinomialHeap *heap);
void   destroy(BinomialHeap *heap);
Status insert(BinomialHeap *heap, int value);
Status get_first(const BinomialHeap *heap, int *value);
Status remove_first(BinomialHeap *heap, int *value);
void   merge(BinomialHeap *heap, BinomialHeap *other);          /* takes everything out of the other heap */

#endif
