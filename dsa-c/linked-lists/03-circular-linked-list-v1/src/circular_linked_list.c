/** The circular linked list's operations. No walk looks for NULL: a lap ends at tail. */
#include "circular_linked_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void destroy(struct node **tail) {
    const char *value;
    while (delete_at_beginning(tail, &value) == STATUS_OK) {
    }
}

/** Count: one lap. O(n). */
int count(const struct node *tail) {
    if (tail == NULL) {
        return 0;
    }
    int n = 1;
    for (const struct node *node = tail->next; node != tail; node = node->next) {
        n++;
    }
    return n;
}

/** Moves the turn on: one pointer changes. O(1). An empty list stays empty. */
void rotate(struct node **tail) {
    if (*tail != NULL) {
        *tail = (*tail)->next;
    }
}

/** Insertion at the beginning: between the last node and the first. O(1) in every case. */
Status insert_at_beginning(struct node **tail, const char *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    if (*tail == NULL) {
        node->next = node;              /* a list of one points at itself */
        *tail = node;
    } else {
        node->next = (*tail)->next;
        (*tail)->next = node;
    }
    return STATUS_OK;
}

/** Insertion at the end: the same place in the circle; then the new node becomes tail. O(1). */
Status insert_at_end(struct node **tail, const char *value) {
    Status status = insert_at_beginning(tail, value);
    if (status == STATUS_OK) {
        rotate(tail);
    }
    return status;
}

/** Unlinks and frees the node after this one. The only node is the node after itself. */
static void delete_after(struct node **tail, struct node *before, const char **value) {
    struct node *old = before->next;
    *value = old->data;
    if (old == before) {
        *tail = NULL;
    } else {
        before->next = old->next;
        if (old == *tail) {
            *tail = before;
        }
    }
    free(old);
}

/** Deletion at the beginning. O(1) in every case. */
Status delete_at_beginning(struct node **tail, const char **value) {
    if (*tail == NULL) {
        return STATUS_UNDERFLOW;
    }
    delete_after(tail, *tail, value);
    return STATUS_OK;
}

/** Deletion at the end: a lap to find the node before tail. O(n). */
Status delete_at_end(struct node **tail, const char **value) {
    if (*tail == NULL) {
        return STATUS_UNDERFLOW;
    }
    struct node *node = *tail;
    while (node->next != *tail) {
        node = node->next;
    }
    delete_after(tail, node, value);
    return STATUS_OK;
}

/** Deletes the first element equal to key. Best O(1), average and worst O(n). */
Status delete_by_key(struct node **tail, const char *key) {
    if (*tail == NULL) {
        return STATUS_NOT_FOUND;
    }
    struct node *before = *tail;
    do {
        if (strcmp(before->next->data, key) == 0) {
            const char *gone;
            delete_after(tail, before, &gone);
            return STATUS_OK;
        }
        before = before->next;
    } while (before != *tail);
    return STATUS_NOT_FOUND;
}

/** Search: how many turns until key, or -1. Best O(1), average and worst O(n). */
int search(const struct node *tail, const char *key) {
    if (tail == NULL) {
        return -1;
    }
    const struct node *node = tail->next;
    int pos = 0;
    do {
        if (strcmp(node->data, key) == 0) {
            return pos;
        }
        node = node->next;
        pos++;
    } while (node != tail->next);
    return -1;
}

/** Display: one lap, and back to where it began. O(n). */
void display(const struct node *tail) {
    if (tail == NULL) {
        printf("(empty)");
        return;
    }
    const struct node *node = tail->next;
    do {
        printf("%s", node->data);
        printf(" -> ");
        node = node->next;
    } while (node != tail->next);
    printf("(back to ");
    printf("%s", tail->next->data);
    printf(")");
}
