/**
 * An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.
 *
 * The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the front.
 * A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both are
 * changed. So an item is found in one step, and after a change it only has to climb or sink.
 *
 * The queue stores the addresses of the priorities, which the caller keeps, and orders them with the caller's
 * comparison function.
 */
#ifndef INDEXED_PRIORITY_QUEUE_H
#define INDEXED_PRIORITY_QUEUE_H

#define NOT_IN (-1)

typedef enum {
    STATUS_OK,
    STATUS_ALREADY_IN,
    STATUS_NOT_FOUND,
    STATUS_NO_SUCH_ITEM,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** Below 0, 0 or above 0 when priority a comes before, equals or comes after priority b. */
typedef int (*CompareFn)(const void *a, const void *b);

typedef struct {
    int items;                      /* the items are numbered from 0 to items - 1 */
    int size;
    int *heap;                      /* the item at each place, row after row */
    int *places;                    /* the place of each item, or NOT_IN */
    const void **priorities;                  /* the priority of each item */
    CompareFn compare;
} IndexedPriorityQueue;

Status create(IndexedPriorityQueue *queue, int items, CompareFn compare);
void   destroy(IndexedPriorityQueue *queue);
int    contains(const IndexedPriorityQueue *queue, int item);
Status insert(IndexedPriorityQueue *queue, int item, const void *priority);
Status change(IndexedPriorityQueue *queue, int item, const void *priority);
Status get_first(const IndexedPriorityQueue *queue, int *item);
Status remove_first(IndexedPriorityQueue *queue, int *item);
Status remove_item(IndexedPriorityQueue *queue, int item);

#endif
