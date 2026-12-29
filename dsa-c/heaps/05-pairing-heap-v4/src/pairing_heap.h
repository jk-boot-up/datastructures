/**
 * A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.
 *
 * A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top
 * nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.
 *
 * The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined
 * in pairs, and then the pairs are joined to one heap, from the last to the first.
 * That is written recursively, one call for each pair.
 *
 * The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef PAIRING_HEAP_H
#define PAIRING_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when element a comes before, equals or comes after element b. */
typedef int (*CompareFn)(const void *a, const void *b);

struct node {
    const void *value;
    struct node *below;             /* the first of the nodes below this one */
    struct node *next;              /* the next node with the same node above */
};

typedef struct {
    struct node *root;
    int size;
    CompareFn compare;
} PairingHeap;

void   create(PairingHeap *heap, CompareFn compare);
void   destroy(PairingHeap *heap);
Status insert(PairingHeap *heap, const void *value);
Status get_first(const PairingHeap *heap, const void **value);
Status remove_first(PairingHeap *heap, const void **value);
void   merge(PairingHeap *heap, PairingHeap *other);          /* takes everything out of the other heap */

#endif
