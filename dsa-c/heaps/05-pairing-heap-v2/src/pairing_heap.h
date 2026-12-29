/**
 * A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.
 *
 * A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top
 * nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.
 *
 * The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined
 * in pairs, and then the pairs are joined to one heap, from the last to the first.
 * That is written recursively, one call for each pair.
 */
#ifndef PAIRING_HEAP_H
#define PAIRING_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

struct node {
    int value;
    struct node *below;             /* the first of the nodes below this one */
    struct node *next;              /* the next node with the same node above */
};

typedef struct {
    struct node *root;
    int size;
} PairingHeap;

void   create(PairingHeap *heap);
void   destroy(PairingHeap *heap);
Status insert(PairingHeap *heap, int value);
Status get_first(const PairingHeap *heap, int *value);
Status remove_first(PairingHeap *heap, int *value);
void   merge(PairingHeap *heap, PairingHeap *other);          /* takes everything out of the other heap */

#endif
