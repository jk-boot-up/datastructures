/** The doubly linked list's operations: every insertion and deletion goes through two small helpers. */
#include "doubly_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

void create(DoublyLinkedList *list) {
    list->head = list->tail = NULL;
}

/** Links a new node between two neighbours; NULL on a side means that end of the list. O(1). */
static Status insert_between(DoublyLinkedList *list, struct node *before, struct node *after, const void *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->prev = before;
    node->next = after;
    if (before == NULL) {
        list->head = node;
    } else {
        before->next = node;
    }
    if (after == NULL) {
        list->tail = node;
    } else {
        after->prev = node;
    }
    return STATUS_OK;
}

/** Makes a node's neighbours point past it, then frees it. O(1): both neighbours are known. */
static Status unlink_node(DoublyLinkedList *list, struct node *node, const void **value) {
    if (node == NULL) {
        return STATUS_UNDERFLOW;
    }
    if (node->prev == NULL) {
        list->head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next == NULL) {
        list->tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    *value = node->data;
    free(node);
    return STATUS_OK;
}

/** Frees every node. A loop in every version: a list too long for recursion must still be freed. */
void destroy(DoublyLinkedList *list) {
    const void *value;
    while (delete_at_beginning(list, &value) == STATUS_OK) {
    }
}

static int count_from(const struct node *node) {
    return node == NULL ? 0 : 1 + count_from(node->next);
}

/** Moves the gap between before and after along by one node at a time, until pos is 0. */
static Status insert_from(DoublyLinkedList *list, struct node *before, struct node *after, int pos, const void *value) {
    if (pos == 0) {
        return insert_between(list, before, after, value);
    }
    if (after == NULL) {
        return STATUS_OUT_OF_RANGE;
    }
    return insert_from(list, after, after->next, pos - 1, value);
}

/** Count: visits every node once. O(n). */
int count(const DoublyLinkedList *list) {
    return count_from(list->head);
}

/** Insertion at the beginning. O(1) in every case. */
Status insert_at_beginning(DoublyLinkedList *list, const void *value) {
    return insert_between(list, NULL, list->head, value);
}

/** Insertion at the end: tail is already known, so there is no walk. O(1) in every case. */
Status insert_at_end(DoublyLinkedList *list, const void *value) {
    return insert_between(list, list->tail, NULL, value);
}

/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
Status insert_at_position(DoublyLinkedList *list, int pos, const void *value) {
    if (pos < 0) {
        return STATUS_OUT_OF_RANGE;
    }
    return insert_from(list, NULL, list->head, pos, value);
}

/** Deletion at the beginning. O(1) in every case. */
Status delete_at_beginning(DoublyLinkedList *list, const void **value) {
    return unlink_node(list, list->head, value);
}

/** Deletion at the end: tail->prev is the new tail, with no walk. O(1) in every case. */
Status delete_at_end(DoublyLinkedList *list, const void **value) {
    return unlink_node(list, list->tail, value);
}

/** The first node from here on whose element equals key, or NULL; *pos gains the nodes passed. */
static struct node *find(struct node *node, const void *key, EqualFn equal, int *pos) {
    if (node == NULL || equal(node->data, key)) {
        return node;
    }
    (*pos)++;
    return find(node->next, key, equal, pos);
}

/** Deletes the first element equal to key. Best O(1), average and worst O(n). */
Status delete_by_key(DoublyLinkedList *list, const void *key, EqualFn equal) {
    int pos = 0;
    const void *value;
    struct node *node = find(list->head, key, equal, &pos);
    return node == NULL ? STATUS_NOT_FOUND : unlink_node(list, node, &value);
}

/** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
int search(const DoublyLinkedList *list, const void *key, EqualFn equal) {
    int pos = 0;
    return find(list->head, key, equal, &pos) == NULL ? -1 : pos;
}

static void swap_pointers(struct node *node) {
    if (node == NULL) {
        return;
    }
    struct node *rest = node->next;
    node->next = node->prev;
    node->prev = rest;
    swap_pointers(rest);
}

/** Reverse: each node's two pointers change places, and so do head and tail. O(n). */
void reverse(DoublyLinkedList *list) {
    swap_pointers(list->head);
    struct node *t = list->head;
    list->head = list->tail;
    list->tail = t;
}

static void display_from(const struct node *node, PrintFn print) {
    if (node == NULL) {
        return;
    }
    printf(node->prev == NULL ? " <- " : " <-> ");
    print(node->data);
    display_from(node->next, print);
}

static void display_backward_from(const struct node *node, PrintFn print) {
    if (node == NULL) {
        return;
    }
    printf(node->next == NULL ? "" : ", ");
    print(node->data);
    display_backward_from(node->prev, print);
}

/** Display from head to tail. O(n). */
void display(const DoublyLinkedList *list, PrintFn print) {
    printf("NULL");
    display_from(list->head, print);
    printf(" -> NULL");
}

/** Display from tail to head, along the prev pointers. O(n). */
void display_backward(const DoublyLinkedList *list, PrintFn print) {
    display_backward_from(list->tail, print);
}
