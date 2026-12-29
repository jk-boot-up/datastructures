/**
 * A Fibonacci heap: a ring of trees, made for elements that often become smaller.
 *
 * In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new
 * element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with
 * everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the
 * trees do not become thin.
 *
 * The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are joined,
 * until all these numbers are different.
 *
 * The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef FIBONACCI_HEAP_H
#define FIBONACCI_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NOT_SMALLER,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when element a comes before, equals or comes after element b. */
typedef int (*CompareFn)(const void *a, const void *b);

/** The heap hands out the node when an element comes in, so that its value can be made smaller later. */
struct node {
    const void *value;
    struct node *above;
    struct node *below;             /* one of the nodes below this one */
    struct node *left;              /* the neighbours: all nodes below the same one stand in a ring */
    struct node *right;
    int children;                   /* how many nodes stand right below this one */
    int lost_one;                   /* one of them has been taken away already */
};

typedef struct {
    struct node *first;             /* the smallest of the tops */
    int size;
    CompareFn compare;
} FibonacciHeap;

void   create(FibonacciHeap *heap, CompareFn compare);
void   destroy(FibonacciHeap *heap);
Status insert(FibonacciHeap *heap, const void *value, struct node **node);        /* node may be NULL if it is not needed */
Status decrease(FibonacciHeap *heap, struct node *node, const void *value);
Status get_first(const FibonacciHeap *heap, const void **value);
Status remove_first(FibonacciHeap *heap, const void **value);
void   merge(FibonacciHeap *heap, FibonacciHeap *other);        /* takes everything out of the other heap */

#endif
