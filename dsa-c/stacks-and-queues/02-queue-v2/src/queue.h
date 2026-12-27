/**
 * A queue of any type on a linked list: elements join at the rear and leave from the front.
 *
 * front is the node that leaves next and rear is the node that joined last. Enqueue links a new node
 * after rear; dequeue moves front on to the next node. Neither walks along the line, so both take one
 * step whatever the length. The first element in is the first out (FIFO).
 *
 * Any type is held through void *: each node stores the address of an element the caller keeps.
 */
#ifndef QUEUE_H
#define QUEUE_H

typedef enum {
    STATUS_OK,
    STATUS_UNDERFLOW,
    STATUS_NO_MEMORY
} Status;

/** True (not 0) when two elements are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

/** Prints one element. */
typedef void (*PrintFn)(const void *element);

typedef struct node {
    const void *data;
    struct node *next;          /* the node behind this one, or NULL for the last in line */
} Node;

typedef struct {
    Node *front;
    Node *rear;
    int size;
} Queue;

void   create(Queue *q);
void   destroy(Queue *q);
int    is_empty(const Queue *q);
Status enqueue(Queue *q, const void *value);
Status dequeue(Queue *q, const void **value);
Status front(const Queue *q, const void **value);
Status rear(const Queue *q, const void **value);
int    search(const Queue *q, const void *key, EqualFn equal);     /* how many are ahead of it, or -1 */
void   display(const Queue *q, PrintFn print);

#endif
