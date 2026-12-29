/**
 * A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.
 *
 * The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows
 * are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the
 * ones below it are at d x i + 1 up to d x i + d.
 *
 * With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a
 * shorter way too, but has to be compared with all the d below it in each row.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * The heap stores the addresses of the elements, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef D_ARY_HEAP_H
#define D_ARY_HEAP_H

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
    int ways;                       /* how many elements may be below each one: 2 makes it a binary heap */
    CompareFn compare;
} DAryHeap;

void   create(DAryHeap *heap, int ways, CompareFn compare);
Status create_from(DAryHeap *heap, int ways, const void *const *values, int n, CompareFn compare);     /* all at once: O(n) */
void   destroy(DAryHeap *heap);
Status insert(DAryHeap *heap, const void *value);
Status get_first(const DAryHeap *heap, const void **value);
Status remove_first(DAryHeap *heap, const void **value);

#endif
