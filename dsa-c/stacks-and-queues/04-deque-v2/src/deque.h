/**
 * A deque (double-ended queue) of any type: elements join and leave at both ends.
 *
 * The elements sit in a circular array: front is the index of the first one, and position i is
 * arr[(front + i) % capacity]. Inserting at the front steps front back one place, wrapping from index 0
 * to the last index, so nothing is shifted at either end. A full array is replaced by one twice as
 * big: that insert is O(n), but it is rare, so an insert is O(1) amortised.
 *
 * Any type is held through void *: the deque stores addresses, and the caller keeps the elements.
 */
#ifndef DEQUE_H
#define DEQUE_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** Prints one element. */
typedef void (*PrintFn)(const void *element);

typedef struct {
    const void **arr;
    int capacity;
    int front;              /* index of the front element */
    int size;
} Deque;

int    create(Deque *d, int capacity);          /* 1 on success, 0 if there is no memory */
void   destroy(Deque *d);
int    is_empty(const Deque *d);
Status insert_front(Deque *d, const void *value);
Status insert_rear(Deque *d, const void *value);
Status delete_front(Deque *d, const void **value);
Status delete_rear(Deque *d, const void **value);
Status get_front(const Deque *d, const void **value);
Status get_rear(const Deque *d, const void **value);
void   display(const Deque *d, PrintFn print);            /* front to rear */
void   display_places(const Deque *d, PrintFn print);     /* as they lie in memory */

#endif
