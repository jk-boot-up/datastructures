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
 */
#ifndef D_ARY_HEAP_H
#define D_ARY_HEAP_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    int *arr;                        /* row after row, with the smallest at place 0 */
    int capacity;
    int size;
    int ways;                       /* how many elements may be below each one: 2 makes it a binary heap */
} DAryHeap;

void   create(DAryHeap *heap, int ways);
Status create_from(DAryHeap *heap, int ways, const int *values, int n);     /* all at once: O(n) */
void   destroy(DAryHeap *heap);
Status insert(DAryHeap *heap, int value);
Status get_first(const DAryHeap *heap, int *value);
Status remove_first(DAryHeap *heap, int *value);

#endif
