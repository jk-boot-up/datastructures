/**
 * A list that never changes. Each change gives a new list, and the old one stays as it was.
 *
 * The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first
 * of them has to lead to something new, and so has the one before it, up to the front. A node counts who leads to it,
 * and is freed when nobody does any more.
 *
 * The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.
 *
 * Any type is held through void *: each node stores the address of a value that the caller keeps.
 */
#ifndef PERSISTENT_LIST_H
#define PERSISTENT_LIST_H

typedef enum {
    STATUS_OK,
    STATUS_NO_SUCH_PLACE,
    STATUS_NO_MEMORY
} Status;

struct node {
    const void *value;
    struct node *next;
    int users;                      /* how many nodes and lists lead to this one */
};

typedef struct {
    struct node *head;
    int size;
} PersistentList;

/* Each of these makes a new list, and it has to be released, like the old one. The new list must be another variable. */
void   create(PersistentList *list);
Status with_first(const PersistentList *old, const void *value, PersistentList *list);
Status without_first(const PersistentList *old, PersistentList *list);
Status with_value(const PersistentList *old, int place, const void *value, PersistentList *list);
Status with_inserted(const PersistentList *old, int place, const void *value, PersistentList *list);
Status without(const PersistentList *old, int place, PersistentList *list);

const void *get(const PersistentList *list, int place);              /* NULL when there is no such place */
void   release(PersistentList *list);

#endif
