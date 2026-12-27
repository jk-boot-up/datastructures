/** The queue's operations. Only search and display walk along the line. */
#include "queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void create(Queue *q) {
    q->front = q->rear = NULL;
    q->size = 0;
}

/** Frees every node. */
void destroy(Queue *q) {
    const char *value;
    while (dequeue(q, &value) == STATUS_OK) {
    }
}

int is_empty(const Queue *q) {
    return q->front == NULL;
}

/** Enqueue: a new node joins after rear and becomes rear. O(1) in every case. */
Status enqueue(Queue *q, const char *value) {
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->next = NULL;
    if (q->rear == NULL) {
        q->front = node;            /* the first in an empty queue is both front and rear */
    } else {
        q->rear->next = node;
    }
    q->rear = node;
    q->size++;
    return STATUS_OK;
}

/** Dequeue: takes the front element, and the node behind it becomes front. O(1) in every case. */
Status dequeue(Queue *q, const char **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    Node *old = q->front;
    *value = old->data;
    q->front = old->next;
    if (q->front == NULL) {
        q->rear = NULL;             /* rear must not point at a freed node */
    }
    free(old);
    q->size--;
    return STATUS_OK;
}

/** The element that leaves next, left where it is. O(1). */
Status front(const Queue *q, const char **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    *value = q->front->data;
    return STATUS_OK;
}

/** The element that joined last, left where it is. O(1). */
Status rear(const Queue *q, const char **value) {
    if (is_empty(q)) {
        return STATUS_UNDERFLOW;
    }
    *value = q->rear->data;
    return STATUS_OK;
}

/** Search from the front. Best case O(1); average and worst case O(n). */
int search(const Queue *q, const char *key) {
    int ahead = 0;
    for (const Node *node = q->front; node != NULL; node = node->next) {
        if (strcmp(node->data, key) == 0) {
            return ahead;
        }
        ahead++;
    }
    return -1;
}

/** Display: every element from the front to the rear. O(n). */
void display(const Queue *q) {
    printf("front");
    for (const Node *node = q->front; node != NULL; node = node->next) {
        printf(" -> ");
        printf("%s", node->data);
    }
    printf(is_empty(q) ? " and rear: empty" : " <- rear");
}
