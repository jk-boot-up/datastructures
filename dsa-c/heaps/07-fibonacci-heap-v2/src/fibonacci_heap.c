/** The heap's operations. Every ring is changed only by join_ring and leave_ring. */
#include "fibonacci_heap.h"

#include <stdlib.h>

enum { MOST_CHILDREN = 64 };        /* more than any heap that fits in memory can need */

void create(FibonacciHeap *heap, CompareFn compare) {
    heap->first = NULL;
    heap->size = 0;
    heap->compare = compare;
}

static int smaller(const FibonacciHeap *heap, const void *a, const void *b) {
    return heap->compare(a, b) < 0;
}

/** Puts a single node to the left of another one, which is the end of the ring that begins there. */
static void join_ring(struct node *place, struct node *node) {
    node->left = place->left;
    node->right = place;
    place->left->right = node;
    place->left = node;
}

/** Takes a node out of its ring. The node above it must not point at it any more. */
static void leave_ring(struct node *node) {
    if (node->above != NULL) {
        node->above->children--;
        if (node->above->below == node) {
            node->above->below = node->right == node ? NULL : node->right;
        }
    }
    node->left->right = node->right;
    node->right->left = node->left;
    node->left = node->right = node;
}

static void add_tree(FibonacciHeap *heap, struct node *tree) {
    if (heap->first == NULL) {
        heap->first = tree;
        return;
    }
    join_ring(heap->first, tree);
    if (smaller(heap, tree->value, heap->first->value)) {
        heap->first = tree;
    }
}

/** Frees the first node; the ones below it become trees of their own. Returns a node of the ring that is left. */
static struct node *without_first(FibonacciHeap *heap) {
    struct node *gone = heap->first;
    while (gone->below != NULL) {
        struct node *child = gone->below;
        leave_ring(child);
        child->above = NULL;
        child->lost_one = 0;
        join_ring(gone, child);
    }
    struct node *rest = gone->right == gone ? NULL : gone->right;
    leave_ring(gone);
    free(gone);
    return rest;
}

void destroy(FibonacciHeap *heap) {
    while (heap->first != NULL) {
        heap->first = without_first(heap);
    }
    heap->size = 0;
}

/** Hangs the larger one of two tops below the smaller one. */
static struct node *link_trees(const FibonacciHeap *heap, struct node *a, struct node *b) {
    struct node *top = smaller(heap, b->value, a->value) ? b : a;
    struct node *under = top == a ? b : a;
    under->above = top;
    if (top->below == NULL) {
        top->below = under;
    } else {
        join_ring(top->below, under);
    }
    top->children++;
    return top;
}

/** Joins trees whose tops have the same number of children, until there are no two alike. */
static void tidy_up(FibonacciHeap *heap, struct node *ring) {
    struct node *trees[MOST_CHILDREN] = {NULL};         /* the tree whose top has 0, 1, 2, ... children */
    while (ring != NULL) {
        struct node *top = ring;
        ring = top->right == top ? NULL : top->right;
        leave_ring(top);
        while (trees[top->children] != NULL) {
            struct node *other = trees[top->children];
            trees[top->children] = NULL;
            top = link_trees(heap, other, top);
        }
        trees[top->children] = top;
    }
    for (int i = 0; i < MOST_CHILDREN; i++) {
        if (trees[i] != NULL) {
            add_tree(heap, trees[i]);
        }
    }
}

/** Takes a node away from the one above it, and makes it a tree of the heap. */
static void take_off(FibonacciHeap *heap, struct node *node) {
    leave_ring(node);
    node->above = NULL;
    node->lost_one = 0;
    add_tree(heap, node);
}

/** Insertion: one more tree in the ring. O(1). */
Status insert(FibonacciHeap *heap, const void *value, struct node **node) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->left = fresh->right = fresh;
    add_tree(heap, fresh);
    heap->size++;
    if (node != NULL) {
        *node = fresh;
    }
    return STATUS_OK;
}

/** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
void merge(FibonacciHeap *heap, FibonacciHeap *other) {
    if (other == heap || other->first == NULL) {
        return;
    }
    if (heap->first == NULL) {
        heap->first = other->first;
    } else {
        struct node *end = heap->first->left, *other_end = other->first->left;
        end->right = other->first;
        other->first->left = end;
        other_end->right = heap->first;
        heap->first->left = other_end;
        if (smaller(heap, other->first->value, heap->first->value)) {
            heap->first = other->first;
        }
    }
    heap->size += other->size;
    other->first = NULL;
    other->size = 0;
}

/** Makes an element of this heap smaller. O(1) on average over many operations. */
Status decrease(FibonacciHeap *heap, struct node *node, const void *value) {
    if (smaller(heap, node->value, value)) {
        return STATUS_NOT_SMALLER;
    }
    node->value = value;
    struct node *above = node->above;
    if (above != NULL && smaller(heap, value, above->value)) {
        take_off(heap, node);
        while (above->above != NULL && above->lost_one) {       /* it loses its second one, so it goes too */
            struct node *next = above->above;
            take_off(heap, above);
            above = next;
        }
        above->lost_one = above->above != NULL;
    }
    if (smaller(heap, value, heap->first->value)) {
        heap->first = node;
    }
    return STATUS_OK;
}

/** The smallest element, which stays in the heap. O(1). */
Status get_first(const FibonacciHeap *heap, const void **value) {
    if (heap->first == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->first->value;
    return STATUS_OK;
}

/** Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one. */
Status remove_first(FibonacciHeap *heap, const void **value) {
    Status status = get_first(heap, value);
    if (status == STATUS_OK) {
        struct node *rest = without_first(heap);
        heap->first = NULL;
        tidy_up(heap, rest);
        heap->size--;
    }
    return status;
}
