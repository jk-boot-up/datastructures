/**
 * A leftist heap: a heap of nodes with pointers, made for merging.
 *
 * No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For
 * each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the
 * right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.
 *
 * Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge:
 * a new element is a heap of one, and when the first is taken, the two parts below it are merged.
 * Merging is written with a loop that goes down and one that comes back up.
 */
#ifndef LEFTIST_HEAP_H
#define LEFTIST_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

struct node {
    int value;
    int way;                        /* the nodes from here to an empty place, always going right */
    struct node *left;
    struct node *right;
};

typedef struct {
    struct node *root;
    int size;
} LeftistHeap;

void   create(LeftistHeap *heap);
void   destroy(LeftistHeap *heap);
Status insert(LeftistHeap *heap, int value);
Status get_first(const LeftistHeap *heap, int *value);
Status remove_first(LeftistHeap *heap, int *value);
void   merge(LeftistHeap *heap, LeftistHeap *other);          /* takes everything out of the other heap */

#endif
