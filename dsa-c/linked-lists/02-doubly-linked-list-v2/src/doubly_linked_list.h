/**
 * A doubly linked list of strings: each node points at the node after it and the node before it.
 *
 * The list keeps head, the first node, and tail, the last. The second pointer in each node costs
 * memory and one more change per operation, and buys two things: the list can be walked backwards, and
 * the last node can be deleted in one step.
 *
 * The walks are written recursively: deal with one node, then call the same function for the rest.
 * Each waiting call keeps a frame on the call stack, so a walk over n nodes needs O(n) extra space.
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

struct node {
    const char *data;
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
Status insert_at_beginning(DoublyLinkedList *list, const char *value);
Status insert_at_end(DoublyLinkedList *list, const char *value);
Status insert_at_position(DoublyLinkedList *list, int pos, const char *value);
Status delete_at_beginning(DoublyLinkedList *list, const char **value);
Status delete_at_end(DoublyLinkedList *list, const char **value);
Status delete_by_key(DoublyLinkedList *list, const char *key);
int    search(const DoublyLinkedList *list, const char *key);      /* the position, or -1 */
void   reverse(DoublyLinkedList *list);
void   display(const DoublyLinkedList *list);
void   display_backward(const DoublyLinkedList *list);

#endif
