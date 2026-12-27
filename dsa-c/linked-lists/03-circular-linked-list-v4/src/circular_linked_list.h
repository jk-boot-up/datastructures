/**
 * A circular linked list of any type: the last node's next points back at the first, so there is no end.
 *
 * The list is one pointer, tail, to the last node: the first is one step on, at tail->next, so both
 * ends are within reach. No next is ever NULL, so a walk must stop when it is back where it began,
 * not when it runs out of nodes. A function that may change tail is given its address.
 *
 * The walks are written recursively. The base case is reaching tail, the last node of the lap; each
 * waiting call keeps a frame on the call stack, so a lap of n nodes needs O(n) extra space.
 *
 * Any type is held through void *: each node stores the address of an element the caller keeps.
 */
#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** True (not 0) when two elements are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

/** Prints one element. */
typedef void (*PrintFn)(const void *element);

struct node {
    const void *data;
    struct node *next;
};

void   destroy(struct node **tail);
int    count(const struct node *tail);
void   rotate(struct node **tail);                      /* the first node becomes the last */
Status insert_at_beginning(struct node **tail, const void *value);
Status insert_at_end(struct node **tail, const void *value);
Status delete_at_beginning(struct node **tail, const void **value);
Status delete_at_end(struct node **tail, const void **value);
Status delete_by_key(struct node **tail, const void *key, EqualFn equal);
int    search(const struct node *tail, const void *key, EqualFn equal);      /* places after the first, or -1 */
void   display(const struct node *tail, PrintFn print);

#endif
