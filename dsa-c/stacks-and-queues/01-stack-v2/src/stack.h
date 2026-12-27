/**
 * A stack of any type on a fixed array: elements are added and removed at one end only, the top.
 *
 * The elements sit in arr[0] to arr[top], and top is the index of the last one pushed, so an empty
 * stack has top == -1. Push and pop move top by one and touch one place, however many elements
 * there are. The last element in is the first out (LIFO).
 *
 * Any type is held through void *: the stack stores the address of each element, and the caller
 * keeps the elements themselves. The compiler cannot check that every address is of the same type.
 */
#ifndef STACK_H
#define STACK_H

typedef enum {
    STATUS_OK,
    STATUS_OVERFLOW,
    STATUS_UNDERFLOW
} Status;

/** True (not 0) when two elements are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

/** Prints one element. */
typedef void (*PrintFn)(const void *element);

typedef struct {
    const void **arr;
    int capacity;
    int top;                /* index of the top element; -1 when empty */
} Stack;

int    create(Stack *s, int capacity);          /* 1 on success, 0 if there is no memory */
void   destroy(Stack *s);
int    is_empty(const Stack *s);
int    is_full(const Stack *s);
Status push(Stack *s, const void *value);
Status pop(Stack *s, const void **value);
Status peek(const Stack *s, const void **value);
int    search(const Stack *s, const void *key, EqualFn equal);     /* places below the top, or -1 */
void   display(const Stack *s, PrintFn print);          /* prints [a, b <- top] */

#endif
