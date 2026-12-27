/** The singly linked list's operations. */
#include "singly_linked_list.h"

#include <stdio.h>
#include <stdlib.h>

/** Frees every node. A loop in every version: a list too long for recursion must still be freed. */
void destroy(struct node **head) {
    while (*head != NULL) {
        struct node *old = *head;
        *head = old->next;
        free(old);
    }
}

/** Count: visits every node once. O(n) time. */
int count(const struct node *head) {
    int n = 0;
    for (; head != NULL; head = head->next) {
        n++;
    }
    return n;
}

/** Insertion at the beginning: the new node points at the old head. O(1) in every case. */
Status insert_at_beginning(struct node **head, const void *value) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->data = value;
    node->next = *head;
    *head = node;
    return STATUS_OK;
}

/** Insertion at the end: walk to the last node, then link one more. O(n). */
Status insert_at_end(struct node **head, const void *value) {
    while (*head != NULL) {
        head = &(*head)->next;          /* head is now the address of some node's next pointer */
    }
    return insert_at_beginning(head, value);
}

/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
Status insert_at_position(struct node **head, int pos, const void *value) {
    if (pos < 0) {
        return STATUS_OUT_OF_RANGE;
    }
    for (int i = 0; i < pos; i++) {
        if (*head == NULL) {
            return STATUS_OUT_OF_RANGE;
        }
        head = &(*head)->next;
    }
    return insert_at_beginning(head, value);
}

/** Deletion at the beginning: head moves on to the second node. O(1) in every case. */
Status delete_at_beginning(struct node **head, const void **value) {
    if (*head == NULL) {
        return STATUS_UNDERFLOW;
    }
    struct node *old = *head;
    *value = old->data;
    *head = old->next;
    free(old);
    return STATUS_OK;
}

/** Deletion at the end: walk to the last node. O(n): nothing points backwards. */
Status delete_at_end(struct node **head, const void **value) {
    while (*head != NULL && (*head)->next != NULL) {
        head = &(*head)->next;
    }
    return delete_at_beginning(head, value);
}

/** Deletes the first element equal to key. Best O(1), average and worst O(n). */
Status delete_by_key(struct node **head, const void *key, EqualFn equal) {
    for (; *head != NULL; head = &(*head)->next) {
        if (equal((*head)->data, key)) {
            const void *gone;
            return delete_at_beginning(head, &gone);
        }
    }
    return STATUS_NOT_FOUND;
}

/** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
int search(const struct node *head, const void *key, EqualFn equal) {
    int pos = 0;
    for (; head != NULL; head = head->next) {
        if (equal(head->data, key)) {
            return pos;
        }
        pos++;
    }
    return -1;
}

/** Reverse: every next pointer is turned round to point at the node before. O(n). */
void reverse(struct node **head) {
    struct node *previous = NULL;
    struct node *node = *head;
    while (node != NULL) {
        struct node *rest = node->next;     /* remember the rest before the link to it is overwritten */
        node->next = previous;
        previous = node;
        node = rest;
    }
    *head = previous;
}

/** Display: every element in order. O(n). */
void display(const struct node *head, PrintFn print) {
    for (; head != NULL; head = head->next) {
        print(head->data);
        printf(" -> ");
    }
    printf("NULL");
}
