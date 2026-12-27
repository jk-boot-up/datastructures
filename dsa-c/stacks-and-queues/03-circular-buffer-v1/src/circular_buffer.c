/** The circular buffer's operations: every index is taken modulo the capacity. */
#include "circular_buffer.h"

#include <stdio.h>
#include <stdlib.h>

int create(CircularBuffer *b, int capacity) {
    b->arr = malloc((size_t) capacity * sizeof *b->arr);
    b->capacity = capacity;
    b->head = b->size = 0;
    return b->arr != NULL;
}

void destroy(CircularBuffer *b) {
    free(b->arr);
    b->arr = NULL;
    b->capacity = b->head = b->size = 0;
}

int is_empty(const CircularBuffer *b) {
    return b->size == 0;
}

int is_full(const CircularBuffer *b) {
    return b->size == b->capacity;
}

/** Write: stores the element after the newest, replacing the oldest when full. O(1) in every case. */
Status write_element(CircularBuffer *b, const char *value) {
    int tail = (b->head + b->size) % b->capacity;
    b->arr[tail] = value;
    if (is_full(b)) {
        b->head = (b->head + 1) % b->capacity;      /* the second oldest is now the oldest */
        return STATUS_REPLACED;
    }
    b->size++;
    return STATUS_OK;
}

/** Read: takes the oldest element out. O(1) in every case. */
Status read_element(CircularBuffer *b, const char **value) {
    if (is_empty(b)) {
        return STATUS_UNDERFLOW;
    }
    get(b, 0, value);
    b->head = (b->head + 1) % b->capacity;
    b->size--;
    return STATUS_OK;
}

/** The element i places after the oldest, left where it is. O(1): the index is computed. */
Status get(const CircularBuffer *b, int i, const char **value) {
    if (i < 0 || i >= b->size) {
        return STATUS_OUT_OF_RANGE;
    }
    int index = (b->head + i) % b->capacity;
    *value = b->arr[index];
    return STATUS_OK;
}

/** Display: the elements from the oldest to the newest. O(n). */
void display(const CircularBuffer *b) {
    printf("[");
    for (int i = 0; i < b->size; i++) {
        int index = (b->head + i) % b->capacity;
        printf("%s", i > 0 ? ", " : "");
        printf("%s", b->arr[index]);
    }
    printf("]");
}

/** The array as it lies in memory, "-" for a place not in use. */
void display_places(const CircularBuffer *b) {
    printf("|");
    for (int i = 0; i < b->capacity; i++) {
        printf(" ");
        if ((i - b->head + b->capacity) % b->capacity < b->size) {
            printf("%s", b->arr[i]);
        } else {
            printf("-");
        }
        printf(" |");
    }
}
