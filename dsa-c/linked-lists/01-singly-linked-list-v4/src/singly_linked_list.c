/** The singly linked list's operations, written recursively, each with a base case. */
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

/** Count: visits every node once. O(n) time, O(n) call-stack space. */
int count(const struct node *head) {
    if (head == NULL) {                 /* base case: no nodes left */
        return 0;
    }
    return 1 + count(head->next);       /* this node, and the rest of the list */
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
    if (*head == NULL) {
        return insert_at_beginning(head, value);
    }
    return insert_at_end(&(*head)->next, value);
}

/** Insertion at a position (0 is the beginning). Best O(1), average and worst O(n). */
Status insert_at_position(struct node **head, int pos, const void *value) {
    if (pos == 0) {
        return insert_at_beginning(head, value);
    }
    if (pos < 0 || *head == NULL) {
        return STATUS_OUT_OF_RANGE;
    }
    return insert_at_position(&(*head)->next, pos - 1, value);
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
    if (*head == NULL || (*head)->next == NULL) {
        return delete_at_beginning(head, value);
    }
    return delete_at_end(&(*head)->next, value);
}

/** Deletes the first element equal to key. Best O(1), average and worst O(n). */
Status delete_by_key(struct node **head, const void *key, EqualFn equal) {
    if (*head == NULL) {
        return STATUS_NOT_FOUND;
    }
    if (equal((*head)->data, key)) {
        const void *gone;
        return delete_at_beginning(head, &gone);
    }
    return delete_by_key(&(*head)->next, key, equal);
}

/** Search: the position of the first element equal to key, or -1. Best O(1), average and worst O(n). */
int search(const struct node *head, const void *key, EqualFn equal) {
    if (head == NULL) {
        return -1;
    }
    if (equal(head->data, key)) {
        return 0;
    }
    int in_rest = search(head->next, key, equal);
    return in_rest == -1 ? -1 : 1 + in_rest;
}

/** Turns the pointers from node onwards round, given the node before it; returns the new first node. */
static struct node *reverse_from(struct node *node, struct node *previous) {
    if (node == NULL) {
        return previous;                /* the old last node is the new head */
    }
    struct node *rest = node->next;
    node->next = previous;
    return reverse_from(rest, node);
}

/** Reverse: every next pointer is turned round to point at the node before. O(n). */
void reverse(struct node **head) {
    *head = reverse_from(*head, NULL);
}

/** Display: every element in order. O(n). */
void display(const struct node *head, PrintFn print) {
    if (head == NULL) {
        printf("NULL");
        return;
    }
    print(head->data);
    printf(" -> ");
    display(head->next, print);
}
