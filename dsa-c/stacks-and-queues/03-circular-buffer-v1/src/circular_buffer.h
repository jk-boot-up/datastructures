/**
 * A circular buffer of strings: a fixed array whose end joins back to its beginning, so when it is full
 * each new element replaces the oldest one.
 *
 * head is the index of the oldest element and size says how many are in use. The element i places
 * after the oldest is in arr[(head + i) % capacity]: the remainder turns the place after the
 * last one into place 0. Nothing is shifted and the array never grows, so writing and reading are O(1).
 */
#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <stddef.h>

typedef enum {
    STATUS_OK,
    STATUS_REPLACED,        /* written, and the oldest element was replaced */
    STATUS_UNDERFLOW,
    STATUS_OUT_OF_RANGE
} Status;

typedef struct {
    const char **arr;
    int capacity;
    int head;               /* index of the oldest element */
    int size;
} CircularBuffer;

int    create(CircularBuffer *b, int capacity);     /* 1 on success, 0 if there is no memory */
void   destroy(CircularBuffer *b);
int    is_empty(const CircularBuffer *b);
int    is_full(const CircularBuffer *b);
Status write_element(CircularBuffer *b, const char *value);
Status read_element(CircularBuffer *b, const char **value);
Status get(const CircularBuffer *b, int i, const char **value);
void   display(const CircularBuffer *b);            /* oldest to newest */
void   display_places(const CircularBuffer *b);     /* as they lie in memory */

#endif
