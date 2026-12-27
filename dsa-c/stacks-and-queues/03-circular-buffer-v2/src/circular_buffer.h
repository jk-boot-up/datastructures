/**
 * A circular buffer of any type: a fixed array whose end joins back to its beginning, so when it is full
 * each new element replaces the oldest one.
 *
 * head is the index of the oldest element and size says how many are in use. The element i places
 * after the oldest is in place (head + i) % capacity: the remainder turns the place after the
 * last one into place 0. Nothing is shifted and the array never grows, so writing and reading are O(1).
 *
 * The array is a block of bytes and every element is elem_size bytes, as qsort sees an array.
 * Elements are copied in and out with memcpy, so the buffer owns its copies: right for a camera,
 * whose next picture overwrites the last one in the caller's memory.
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
    unsigned char *data;        /* capacity x elem_size bytes */
    size_t elem_size;
    int capacity;
    int head;               /* index of the oldest element */
    int size;
} CircularBuffer;

/** Prints one element. */
typedef void (*PrintFn)(const void *element);

int    create(CircularBuffer *b, int capacity, size_t elem_size);     /* 1 on success, 0 if there is no memory */
void   destroy(CircularBuffer *b);
int    is_empty(const CircularBuffer *b);
int    is_full(const CircularBuffer *b);
Status write_element(CircularBuffer *b, const void *value);
Status read_element(CircularBuffer *b, void *value);
Status get(const CircularBuffer *b, int i, void *value);
void   display(const CircularBuffer *b, PrintFn print);            /* oldest to newest */
void   display_places(const CircularBuffer *b, PrintFn print);     /* as they lie in memory */

#endif
