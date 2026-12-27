/**
 * A doubly linked list of any type: each node points at the node after it and the node before it.
 *
 * The list keeps head, the first node, and tail, the last. The second pointer in each node costs
 * memory and one more change per operation, and buys two things: the list can be walked backwards, and
 * the last node can be deleted in one step.
 *
 * The walks are written recursively: deal with one node, then call the same function for the rest.
 * Each waiting call keeps a frame on the call stack, so a walk over n nodes needs O(n) extra space.
 *
 * Any type is held through void *: each node stores the address of an element the caller keeps.
 */
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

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
    struct node *prev;
    struct node *next;
};

typedef struct {
    struct node *head;
    struct node *tail;
} DoublyLinkedList;

void   create(DoublyLinkedList *list);
void   destroy(DoublyLinkedList *list);
int    count(const DoublyLinkedList *list);
Status insert_at_beginning(DoublyLinkedList *list, const void *value);
Status insert_at_end(DoublyLinkedList *list, const void *value);
Status insert_at_position(DoublyLinkedList *list, int pos, const void *value);
Status delete_at_beginning(DoublyLinkedList *list, const void **value);
Status delete_at_end(DoublyLinkedList *list, const void **value);
Status delete_by_key(DoublyLinkedList *list, const void *key, EqualFn equal);
int    search(const DoublyLinkedList *list, const void *key, EqualFn equal);      /* the position, or -1 */
void   reverse(DoublyLinkedList *list);
void   display(const DoublyLinkedList *list, PrintFn print);
void   display_backward(const DoublyLinkedList *list, PrintFn print);

#endif
