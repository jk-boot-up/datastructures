/** The heap's operations, written as loops. */
#include "leftist_heap.h"

#include <stdlib.h>

void create(LeftistHeap *heap, CompareFn compare) {
    heap->root = NULL;
    heap->size = 0;
    heap->compare = compare;
}

static int smaller(const LeftistHeap *heap, const void *a, const void *b) {
    return heap->compare(a, b) < 0;
}

/** Frees every node with a loop: left nodes are turned up to the top until the top has only a right one. */
void destroy(LeftistHeap *heap) {
    struct node *top = heap->root;
    while (top != NULL) {
        struct node *next = top->left;
        if (next != NULL) {
            top->left = next->right;
            next->right = top;
        } else {
            next = top->right;
            free(top);
        }
        top = next;
    }
    heap->root = NULL;
    heap->size = 0;
}

/** Puts the longer way on the left, and counts the way on the right again. */
static void settle(struct node *node) {
    if (node->left == NULL || (node->right != NULL && node->left->way < node->right->way)) {
        struct node *side = node->left;
        node->left = node->right;
        node->right = side;
    }
    node->way = node->right == NULL ? 1 : node->right->way + 1;
}

/** Merges two parts, either of which may be NULL, and returns the top node. */
static struct node *join(const LeftistHeap *heap, struct node *one, struct node *two) {
    struct node *back = NULL;                           /* the way back: each node on it points up for now */
    while (one != NULL && two != NULL) {
        if (smaller(heap, two->value, one->value)) {
            struct node *other = one;
            one = two;
            two = other;
        }
        struct node *next = one->right;
        one->right = back;
        back = one;
        one = next;
    }
    struct node *top = one == NULL ? two : one;
    while (back != NULL) {
        struct node *above = back->right;
        back->right = top;
        settle(back);
        top = back;
        back = above;
    }
    return top;
}

/** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
Status insert(LeftistHeap *heap, const void *value) {
    struct node *fresh = calloc(1, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    fresh->value = value;
    fresh->way = 1;
    heap->root = join(heap, heap->root, fresh);
    heap->size++;
    return STATUS_OK;
}

/** Takes every element of another heap, which is empty afterwards. O(log n). */
void merge(LeftistHeap *heap, LeftistHeap *other) {
    if (other != heap) {
        heap->root = join(heap, heap->root, other->root);
        heap->size += other->size;
        other->root = NULL;
        other->size = 0;
    }
}

/** The smallest element, which stays in the heap. O(1). */
Status get_first(const LeftistHeap *heap, const void **value) {
    if (heap->root == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->root->value;
    return STATUS_OK;
}

/** Takes the smallest element out: the two parts below it are merged. O(log n). */
Status remove_first(LeftistHeap *heap, const void **value) {
    struct node *gone = heap->root;
    if (gone == NULL) {
        return STATUS_UNDERFLOW;
    }
    *value = gone->value;
    heap->root = join(heap, gone->left, gone->right);
    free(gone);
    heap->size--;
    return STATUS_OK;
}
