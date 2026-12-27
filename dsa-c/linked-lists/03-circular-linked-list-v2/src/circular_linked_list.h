/**
 * A circular linked list of strings: the last node's next points back at the first, so there is no end.
 *
 * The list is one pointer, tail, to the last node: the first is one step on, at tail->next, so both
 * ends are within reach. No next is ever NULL, so a walk must stop when it is back where it began,
 * not when it runs out of nodes. A function that may change tail is given its address.
 *
 * The walks are written recursively. The base case is reaching tail, the last node of the lap; each
 * waiting call keeps a frame on the call stack, so a lap of n nodes needs O(n) extra space.
 */
#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

struct node {
    const char *data;
    struct node *next;
};

void   destroy(struct node **tail);
int    count(const struct node *tail);
void   rotate(struct node **tail);                      /* the first node becomes the last */
Status insert_at_beginning(struct node **tail, const char *value);
Status insert_at_end(struct node **tail, const char *value);
Status delete_at_beginning(struct node **tail, const char **value);
Status delete_at_end(struct node **tail, const char **value);
Status delete_by_key(struct node **tail, const char *key);
int    search(const struct node *tail, const char *key);      /* places after the first, or -1 */
void   display(const struct node *tail);

#endif
