/** The heap's operations, with climbing and sinking written recursively. */
#include "binary_heap.h"

#include <stdlib.h>

void create(BinaryHeap *heap, CompareFn compare) {
    heap->arr = NULL;
    heap->capacity = heap->size = 0;
    heap->compare = compare;
}

void destroy(BinaryHeap *heap) {
    free(heap->arr);
    heap->arr = NULL;
    heap->capacity = heap->size = 0;
}

static int smaller(const BinaryHeap *heap, const void *a, const void *b) {
    return heap->compare(a, b) < 0;
}

/** Finds the place for a value that starts at the given place, on the way up. */
static void climb(BinaryHeap *heap, int place, const void *value) {
    int above = (place - 1) / 2;
    if (place == 0 || !smaller(heap, value, heap->arr[above])) {
        heap->arr[place] = value;               /* base case: nothing larger is above it */
    } else {
        heap->arr[place] = heap->arr[above];
        climb(heap, above, value);
    }
}

/** Finds the place for a value that starts at the given place, on the way down. */
static void sink(BinaryHeap *heap, int place, const void *value) {
    int below = 2 * place + 1;
    if (below + 1 < heap->size && smaller(heap, heap->arr[below + 1], heap->arr[below])) {
        below++;                                /* the smaller of the two below */
    }
    if (below >= heap->size || !smaller(heap, heap->arr[below], value)) {
        heap->arr[place] = value;               /* base case: nothing smaller is below it */
    } else {
        heap->arr[place] = heap->arr[below];
        sink(heap, below, value);
    }
}

/** A heap of n values at once: every place that has something below it sinks, from the last to the first. O(n). */
Status create_from(BinaryHeap *heap, const void *const *values, int n, CompareFn compare) {
    create(heap, compare);
    if (n == 0) {
        return STATUS_OK;
    }
    heap->arr = malloc((size_t) n * sizeof *heap->arr);
    if (heap->arr == NULL) {
        return STATUS_NO_MEMORY;
    }
    heap->capacity = heap->size = n;
    for (int i = 0; i < n; i++) {
        heap->arr[i] = values[i];
    }
    for (int place = n / 2 - 1; place >= 0; place--) {
        sink(heap, place, heap->arr[place]);
    }
    return STATUS_OK;
}

/** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
Status insert(BinaryHeap *heap, const void *value) {
    if (heap->size == heap->capacity) {
        int capacity = heap->capacity == 0 ? 8 : 2 * heap->capacity;
        const void **bigger = realloc(heap->arr, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            return STATUS_NO_MEMORY;            /* the old array is still there, and still correct */
        }
        heap->arr = bigger;
        heap->capacity = capacity;
    }
    heap->size++;
    climb(heap, heap->size - 1, value);
    return STATUS_OK;
}

/** The smallest element, which stays in the heap. O(1). */
Status get_first(const BinaryHeap *heap, const void **value) {
    if (heap->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->arr[0];
    return STATUS_OK;
}

/** Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n). */
Status remove_first(BinaryHeap *heap, const void **value) {
    if (heap->size == 0) {
        return STATUS_UNDERFLOW;
    }
    *value = heap->arr[0];
    heap->size--;
    if (heap->size > 0) {
        sink(heap, 0, heap->arr[heap->size]);
    }
    return STATUS_OK;
}
