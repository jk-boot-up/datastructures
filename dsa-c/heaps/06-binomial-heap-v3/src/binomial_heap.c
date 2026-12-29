/** The heap's operations, written as loops. */
#include "binomial_heap.h"

#include <stdlib.h>

void create(BinomialHeap *heap, CompareFn compare) {
    heap->root = NULL;
    heap->size = 0;
    heap->compare = compare;
}

static int smaller(const BinomialHeap *heap, const void *a, const void *b) {
    return heap->compare(a, b) < 0;
}

/** Frees every node with a loop: lower nodes are turned up to the top until the top has only a next one. */
void destroy(BinomialHeap *heap) {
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

/** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
static struct node *link_trees(const BinomialHeap *heap, struct node *a, struct node *b) {
    struct node *top = smaller(heap, b->value, a->value) ? b : a;
    struct node *under = top == a ? b : a;
    under->next = top->below;
    top->below = under;
    top->size *= 2;
    return top;
}

/** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
static struct node *join(const BinomialHeap *heap, struct node *a, struct node *b) {
    struct node *first = NULL;
    struct node *last = NULL;
    struct node *carry = NULL;
    while (carry != NULL || (a != NULL && b != NULL)) {
        int size = carry != NULL ? carry->size : a->size < b->size ? a->size : b->size;
        struct node *one = carry;
        carry = NULL;
        if (a != NULL && a->size == size) {
            struct node *rest = a->next;
            if (one == NULL) {
                one = a;
            } else {
                carry = link_trees(heap, one, a);
                one = NULL;
            }
            a = rest;
        }
        if (b != NULL && b->size == size) {
            struct node *rest = b->next;
            if (one == NULL) {
                one = b;
            } else {
                carry = link_trees(heap, one, b);
                one = NULL;
            }
            b = rest;
        }
        if (one != NULL) {          /* the only one of its size, so it stays */
            if (last == NULL) {
                first = one;
            } else {
                last->next = one;
            }
            last = one;
        }
    }
    struct node *others = a == NULL ? b : a;
    if (last == NULL) {
        return others;
    }
    last->next = others;
    return first;
}

/** The top of the tree with the smallest element, or NULL. There are at most log2(n) + 1 trees to look at. */
static struct node *smallest_top(const BinomialHeap *heap) {
    struct node *smallest = heap->root;
    for (struct node *top = heap->root; top != NULL; top = top->next) {
        if (smaller(heap, top->value, smallest->value)) {
            smallest = top;
        }
    }
    return smallest;
}

/** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
Status insert(BinomialHeap *heap, const void *value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->size = 1;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}

/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(BinomialHeap *heap, BinomialHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}

/** The smallest element, which stays in the heap. O(log n). */
Status get_first(const BinomialHeap *heap, const void **value) {
    const struct node *smallest = smallest_top(heap);
    if (smallest == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = smallest->value;
    return STATUS_OK;
}

/** Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n). */
Status remove_first(BinomialHeap *heap, const void **value) {
    struct node *gone = smallest_top(heap);
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    struct node **link_to_it = &heap->root;
    while (*link_to_it != gone) {
        link_to_it = &(*link_to_it)->next;
    }
    *link_to_it = gone->next;
    struct node *trees = NULL;                  /* the ones below it, turned round: the smallest tree first */
    for (struct node *tree = gone->below; tree != NULL; ) {
        struct node *next = tree->next;
        tree->next = trees;
        trees = tree;
        tree = next;
    }
    heap->root = join(heap, heap->root, trees);
    heap->size--;
    *value = gone->value;
    free(gone);
    return STATUS_OK;
}
