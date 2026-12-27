/**
 * A stack of strings on a fixed array: elements are added and removed at one end only, the top.
 *
 * The elements sit in arr[0] to arr[top], and top is the index of the last one pushed, so an empty
 * stack has top == -1. Push and pop move top by one and touch one place, however many elements
 * there are. The last element in is the first out (LIFO).
 */
#ifndef STACK_H
#define STACK_H

typedef enum {
    STATUS_OK,
    STATUS_OVERFLOW,
    STATUS_UNDERFLOW
} Status;

typedef struct {
    const char **arr;
    int capacity;
    int top;                /* index of the top element; -1 when empty */
} Stack;

int    create(Stack *s, int capacity);          /* 1 on success, 0 if there is no memory */
void   destroy(Stack *s);
int    is_empty(const Stack *s);
int    is_full(const Stack *s);
Status push(Stack *s, const char *value);
Status pop(Stack *s, const char **value);
Status peek(const Stack *s, const char **value);
int    search(const Stack *s, const char *key);     /* places below the top, or -1 */
void   display(const Stack *s);          /* prints [a, b <- top] */

#endif
