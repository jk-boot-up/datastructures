/**
 * A singly linked list of any type: each node holds one element and a pointer to the next node.
 *
 * The list is one pointer, head, to the first node; the last node's next is NULL. Inserting or
 * deleting at a known place changes one or two pointers and shifts nothing, but reaching a place means
 * walking there from head. A function that may change head is given its address, struct node **head.
 *
 * Every walk here is written recursively: deal with one node, then call the same function for the rest
 * of the list, until the rest is NULL. Each waiting call keeps a frame on the call stack, so a walk
 * over n nodes needs O(n) extra space, and a very long list overflows the stack.
 *
 * Any type is held through void *: each node stores the address of an element the caller keeps.
 */
#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_OUT_OF_RANGE,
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

void   destroy(struct node **head);
int    count(const struct node *head);
Status insert_at_beginning(struct node **head, const void *value);
Status insert_at_end(struct node **head, const void *value);
Status insert_at_position(struct node **head, int pos, const void *value);
Status delete_at_beginning(struct node **head, const void **value);
Status delete_at_end(struct node **head, const void **value);
Status delete_by_key(struct node **head, const void *key, EqualFn equal);
int    search(const struct node *head, const void *key, EqualFn equal);      /* the position, or -1 */
void   reverse(struct node **head);
void   display(const struct node *head, PrintFn print);

#endif
