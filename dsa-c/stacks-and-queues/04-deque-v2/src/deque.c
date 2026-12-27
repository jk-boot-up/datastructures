/** The deque's operations: both ends move round one circular array. */
#include "deque.h"

#include <stdio.h>
#include <stdlib.h>

int create(Deque *d, int capacity) {
    d->arr = malloc((size_t) capacity * sizeof *d->arr);
    d->capacity = capacity;
    d->front = d->size = 0;
    return d->arr != NULL;
}

void destroy(Deque *d) {
    free(d->arr);
    d->arr = NULL;
    d->capacity = d->front = d->size = 0;
}

int is_empty(const Deque *d) {
    return d->size == 0;
}

/**
 * Replaces a full array with one twice as big, copying the elements in order from index 0. O(n).
 * realloc would not do: it keeps every element at its old index, and a wrapped deque would break.
 */
static int grow_if_full(Deque *d) {
    if (d->size < d->capacity) {
        return 1;
    }
    const void **bigger = malloc((size_t) (2 * d->capacity) * sizeof *bigger);
    if (bigger == NULL) {
        return 0;
    }
    for (int i = 0; i < d->size; i++) {
        bigger[i] = d->arr[(d->front + i) % d->capacity];
    }
    free(d->arr);
    d->arr = bigger;
    d->capacity *= 2;
    d->front = 0;
    return 1;
}

/** Insertion at the front: step front back one place and write there. O(1) amortised, O(n) worst case. */
Status insert_front(Deque *d, const void *value) {
    if (!grow_if_full(d)) {
        return STATUS_NO_MEMORY;
    }
    d->front = (d->front - 1 + d->capacity) % d->capacity;      /* the % of a negative number is negative */
    d->arr[d->front] = value;
    d->size++;
    return STATUS_OK;
}

/** Insertion at the rear: write in the place after the last element. O(1) amortised, O(n) worst case. */
Status insert_rear(Deque *d, const void *value) {
    if (!grow_if_full(d)) {
        return STATUS_NO_MEMORY;
    }
    d->arr[(d->front + d->size) % d->capacity] = value;
    d->size++;
    return STATUS_OK;
}

/** Deletion at the front: front moves on one place. O(1) in every case. */
Status delete_front(Deque *d, const void **value) {
    if (get_front(d, value) == STATUS_UNDERFLOW) {
        return STATUS_UNDERFLOW;
    }
    d->front = (d->front + 1) % d->capacity;
    d->size--;
    return STATUS_OK;
}

/** Deletion at the rear: there is one element fewer. O(1) in every case. */
Status delete_rear(Deque *d, const void **value) {
    if (get_rear(d, value) == STATUS_UNDERFLOW) {
        return STATUS_UNDERFLOW;
    }
    d->size--;
    return STATUS_OK;
}

/** The element at the front, left where it is. O(1). */
Status get_front(const Deque *d, const void **value) {
    if (is_empty(d)) {
        return STATUS_UNDERFLOW;
    }
    *value = d->arr[d->front];
    return STATUS_OK;
}

/** The element at the rear, left where it is. O(1). */
Status get_rear(const Deque *d, const void **value) {
    if (is_empty(d)) {
        return STATUS_UNDERFLOW;
    }
    *value = d->arr[(d->front + d->size - 1) % d->capacity];
    return STATUS_OK;
}

/** Display: every element from the front to the rear. O(n). */
void display(const Deque *d, PrintFn print) {
    printf("[");
    for (int i = 0; i < d->size; i++) {
        printf("%s", i > 0 ? ", " : "");
        print(d->arr[(d->front + i) % d->capacity]);
    }
    printf("]");
}

/** The array as it lies in memory, "-" for a place not in use. */
void display_places(const Deque *d, PrintFn print) {
    printf("|");
    for (int i = 0; i < d->capacity; i++) {
        printf(" ");
        if ((i - d->front + d->capacity) % d->capacity < d->size) {
            print(d->arr[i]);
        } else {
            printf("-");
        }
        printf(" |");
    }
}
