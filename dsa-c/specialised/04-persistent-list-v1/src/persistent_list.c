/** Making new lists out of old ones, with loops. */
#include "persistent_list.h"

#include <stdlib.h>

void create(PersistentList *list) {
    list->head = NULL;
    list->size = 0;
}

/** One more leads to this node. */
static struct node *use(struct node *node) {
    if (node != NULL) {
        node->users++;
    }
    return node;
}

/** One less leads to this node. When it was the last one, the node goes, and one less leads to the next node. */
static void let_go(struct node *node) {
    while (node != NULL && --node->users == 0) {
        struct node *next = node->next;
        free(node);
        node = next;
    }
}

void release(PersistentList *list) {
    let_go(list->head);
    create(list);
}

/** A new node that leads to the next one, which has been counted already. Without memory, the next one is let go. */
static struct node *new_node(const char *value, struct node *next) {
    struct node *node = malloc(sizeof *node);
    if (node == NULL) {
        let_go(next);
        return NULL;
    }
    node->value = value;
    node->next = next;
    node->users = 1;
    return node;
}

const char *get(const PersistentList *list, int place) {
    if (place < 0 || place >= list->size) {
        return NULL;
    }
    const struct node *node = list->head;
    for (int i = 0; i < place; i++) {
        node = node->next;
    }
    return node->value;
}

/** Always O(1): one new node, and all others are shared. */
Status with_first(const PersistentList *old, const char *value, PersistentList *list) {
    list->head = new_node(value, use(old->head));
    list->size = list->head == NULL ? 0 : old->size + 1;
    return list->head == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

/** Always O(1), and nothing is made. */
Status without_first(const PersistentList *old, PersistentList *list) {
    create(list);
    if (old->size == 0) {
        return STATUS_NO_SUCH_PLACE;
    }
    list->head = use(old->head->next);
    list->size = old->size - 1;
    return STATUS_OK;
}

/** The node at a place, or NULL behind the last one. */
static struct node *node_at(const PersistentList *list, int place) {
    struct node *node = list->head;
    for (int i = 0; i < place; i++) {
        node = node->next;
    }
    return node;
}

/** Copies the first nodes, and puts the rest behind them, which has been counted already. */
static Status copied(const PersistentList *old, int count, struct node *rest, int size, PersistentList *list) {
    const struct node *next = old->head;
    struct node **last = &list->head;
    create(list);
    for (int i = 0; i < count; i++) {
        *last = new_node(next->value, NULL);
        if (*last == NULL) {
            let_go(rest);
            release(list);
            return STATUS_NO_MEMORY;
        }
        last = &(*last)->next;
        next = next->next;
    }
    *last = rest;
    list->size = size;
    return STATUS_OK;
}

/** Best O(1), average and worst O(n). */
Status with_value(const PersistentList *old, int place, const char *value, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    struct node *node = new_node(value, use(node_at(old, place)->next));
    return node == NULL ? STATUS_NO_MEMORY : copied(old, place, node, old->size, list);
}

/** All from the place on come behind the new value. Best O(1), average and worst O(n). */
Status with_inserted(const PersistentList *old, int place, const char *value, PersistentList *list) {
    create(list);
    if (place < 0 || place > old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    struct node *node = new_node(value, use(node_at(old, place)));
    return node == NULL ? STATUS_NO_MEMORY : copied(old, place, node, old->size + 1, list);
}

/** Best O(1), average and worst O(n). */
Status without(const PersistentList *old, int place, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    return copied(old, place, use(node_at(old, place)->next), old->size - 1, list);
}
