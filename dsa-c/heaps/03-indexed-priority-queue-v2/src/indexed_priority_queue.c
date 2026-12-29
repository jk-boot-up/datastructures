/** The queue's operations. The heap and the array of places are only ever changed together, by set. */
#include "indexed_priority_queue.h"

#include <stdlib.h>

/** An empty queue for the items 0 to items - 1. O(items). */
Status create(IndexedPriorityQueue *queue, int items, CompareFn compare) {
    queue->items = items;
    queue->size = 0;
    queue->heap = malloc((size_t) items * sizeof *queue->heap);
    queue->places = malloc((size_t) items * sizeof *queue->places);
    queue->priorities = malloc((size_t) items * sizeof *queue->priorities);
    queue->compare = compare;
    if (queue->heap == NULL || queue->places == NULL || queue->priorities == NULL) {
        destroy(queue);
        return STATUS_NO_MEMORY;
    }
    for (int item = 0; item < items; item++) {
        queue->places[item] = NOT_IN;
    }
    return STATUS_OK;
}

void destroy(IndexedPriorityQueue *queue) {
    free(queue->heap);
    free(queue->places);
    free(queue->priorities);
    queue->heap = queue->places = NULL;
    queue->priorities = NULL;
    queue->items = queue->size = 0;
}

int contains(const IndexedPriorityQueue *queue, int item) {
    return item >= 0 && item < queue->items && queue->places[item] != NOT_IN;
}

/** Puts an item at a place, and writes the place down. */
static void set(IndexedPriorityQueue *queue, int place, int item) {
    queue->heap[place] = item;
    queue->places[item] = place;
}

static int before(const IndexedPriorityQueue *queue, int item, int other) {
    return queue->compare(queue->priorities[item], queue->priorities[other]) < 0;
}

static void climb(IndexedPriorityQueue *queue, int item) {
    int place = queue->places[item];
    while (place > 0 && before(queue, item, queue->heap[(place - 1) / 2])) {
        set(queue, place, queue->heap[(place - 1) / 2]);
        place = (place - 1) / 2;
    }
    set(queue, place, item);
}

static void sink(IndexedPriorityQueue *queue, int item) {
    int place = queue->places[item];
    while (2 * place + 1 < queue->size) {
        int below = 2 * place + 1;
        if (below + 1 < queue->size && before(queue, queue->heap[below + 1], queue->heap[below])) {
            below++;                            /* the one of the two below that comes first */
        }
        if (!before(queue, queue->heap[below], item)) {
            break;
        }
        set(queue, place, queue->heap[below]);
        place = below;
    }
    set(queue, place, item);
}

/** Insertion: at the end, and then up. Average O(1), worst O(log n). */
Status insert(IndexedPriorityQueue *queue, int item, const void *priority) {
    if (item < 0 || item >= queue->items) {
        return STATUS_NO_SUCH_ITEM;
    }
    if (contains(queue, item)) {
        return STATUS_ALREADY_IN;
    }
    queue->priorities[item] = priority;
    set(queue, queue->size, item);
    queue->size++;
    climb(queue, item);
    return STATUS_OK;
}

/** Gives an item a new priority, smaller or larger. O(log n). */
Status change(IndexedPriorityQueue *queue, int item, const void *priority) {
    if (!contains(queue, item)) {
        return STATUS_NOT_FOUND;
    }
    queue->priorities[item] = priority;
    climb(queue, item);                         /* only one of the two does anything */
    sink(queue, item);
    return STATUS_OK;
}

/** The item with the smallest priority, which stays in the queue. O(1). */
Status get_first(const IndexedPriorityQueue *queue, int *item) {
    if (queue->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *item = queue->heap[0];
    return STATUS_OK;
}

/** Takes the item with the smallest priority out. O(log n). */
Status remove_first(IndexedPriorityQueue *queue, int *item) {
    Status status = get_first(queue, item);
    return status == STATUS_OK ? remove_item(queue, *item) : status;
}

/** Takes any item out: the last one goes to its place, and then up or down. O(log n). */
Status remove_item(IndexedPriorityQueue *queue, int item) {
    if (!contains(queue, item)) {
        return STATUS_NOT_FOUND;
    }
    queue->size--;
    int last = queue->heap[queue->size];
    set(queue, queue->places[item], last);
    queue->places[item] = NOT_IN;
    if (last != item) {
        climb(queue, last);
        sink(queue, last);
    }
    return STATUS_OK;
}
