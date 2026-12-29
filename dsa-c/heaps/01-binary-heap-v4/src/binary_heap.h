/**
 * A binary heap: the smallest element is always at the front, and nothing else is promised.
 *
 * It is a binary tree in which no element is smaller than the one above it. Every row is full, except that the
 * last one may still be filling from the left. Such a tree has no gaps, so it needs no pointers and is kept in an
 * array, row after row: the element above place i is at (i - 1) / 2, and the two below it are at 2i + 1 and 2i + 2.
 *
 * A new element starts at the end and climbs while it is smaller than the one above. When the first one is taken,
 * the last takes its place and sinks while one below it is smaller. Both ways are at most as long as the tree is
 * high.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when element a comes before, equals or comes after element b. */
typedef int (*CompareFn)(const void *a, const void *b);

typedef struct {
    const void **arr;                        /* row after row, with the smallest at place 0 */
    int capacity;
    int size;
    CompareFn compare;
} BinaryHeap;

void   create(BinaryHeap *heap, CompareFn compare);
Status create_from(BinaryHeap *heap, const void *const *values, int n, CompareFn compare);     /* all at once: O(n) */
void   destroy(BinaryHeap *heap);
Status insert(BinaryHeap *heap, const void *value);
Status get_first(const BinaryHeap *heap, const void **value);
Status remove_first(BinaryHeap *heap, const void **value);

#endif
