/** The heap's operations, written recursively. */
#include "pairing_heap.h"

#include <stdlib.h>

void create(PairingHeap *heap) {
    heap->root = NULL;
    heap->size = 0;
}

static int smaller(const PairingHeap *heap, int a, int b) {
    (void) heap;
    return a < b;
}

/** Frees every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
void destroy(PairingHeap *heap) {
    struct node *top = heap->root;
    while (top != NULL) {
        struct node *next = top->below;
        if (next != NULL) {
            top->below = next->next;
            next->next = top;
        } else {
            next = top->next;
            free(top);
        }
        top = next;
    }
    heap->root = NULL;
    heap->size = 0;
}

/** Hangs the larger one of two top nodes below the smaller one. Either may be NULL. */
static struct node *join(const PairingHeap *heap, struct node *a, struct node *b) {
    if (a == NULL || b == NULL) {
        return a == NULL ? b : a;
    }
    struct node *top = smaller(heap, b->value, a->value) ? b : a;
    struct node *under = top == a ? b : a;
    under->next = top->below;
    top->below = under;
    return top;
}

/** Joins the first two of a row, and then joins that pair with all that comes from the rest. */
static struct node *join_all(const PairingHeap *heap, struct node *first) {
    if (first == NULL || first->next == NULL) {
        return first;                                   /* base case: nothing left to join */
    }
    struct node *second = first->next;
    struct node *rest = second->next;
    first->next = second->next = NULL;
    struct node *pair = join(heap, first, second);
    return join(heap, pair, join_all(heap, rest));
}

/** Insertion: a heap with only the new element is merged with this one. O(1). */
Status insert(PairingHeap *heap, int value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}

/** Takes every element of another heap, which is empty afterwards. O(1). */
void merge(PairingHeap *heap, PairingHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}

/** The smallest element, which stays in the heap. O(1). */
Status get_first(const PairingHeap *heap, int *value) {
    if (heap->root == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->root->value;
    return STATUS_OK;
}

/** Takes the smallest element out, and joins the row that is left. Average O(log n) over many, worst O(n) for one. */
Status remove_first(PairingHeap *heap, int *value) {
    struct node *gone = heap->root;
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = gone->value;
    heap->root = join_all(heap, gone->below);
    free(gone);
    heap->size--;
    return STATUS_OK;
}
