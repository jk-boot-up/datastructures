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
 *
 * The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef LEFTIST_HEAP_H
#define LEFTIST_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when element a comes before, equals or comes after element b. */
typedef int (*CompareFn)(const void *a, const void *b);

struct node {
    const void *value;
    int way;                        /* the nodes from here to an empty place, always going right */
    struct node *left;
    struct node *right;
};

typedef struct {
    struct node *root;
    int size;
    CompareFn compare;
} LeftistHeap;

void   create(LeftistHeap *heap, CompareFn compare);
void   destroy(LeftistHeap *heap);
Status insert(LeftistHeap *heap, const void *value);
Status get_first(const LeftistHeap *heap, const void **value);
Status remove_first(LeftistHeap *heap, const void **value);
void   merge(LeftistHeap *heap, LeftistHeap *other);          /* takes everything out of the other heap */

#endif
