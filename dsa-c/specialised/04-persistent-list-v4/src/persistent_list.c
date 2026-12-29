/** Making new lists out of old ones, recursively. */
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
static struct node *new_node(const void *value, struct node *next) {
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

const void *get(const PersistentList *list, int place) {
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
Status with_first(const PersistentList *old, const void *value, PersistentList *list) {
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

/* Without memory, these return NULL and set the status. */

static struct node *changed(const struct node *node, int place, const void *value, Status *status) {
    struct node *rest = place == 0 ? use(node->next) : changed(node->next, place - 1, value, status);
    struct node *copy = *status == STATUS_OK ? new_node(place == 0 ? value : node->value, rest) : NULL;
    *status = copy == NULL ? STATUS_NO_MEMORY : STATUS_OK;
    return copy;
}

static struct node *inserted(struct node *node, int place, const void *value, Status *status) {
    struct node *rest = place == 0 ? use(node) : inserted(node->next, place - 1, value, status);
    struct node *copy = *status == STATUS_OK ? new_node(place == 0 ? value : node->value, rest) : NULL;
    *status = copy == NULL ? STATUS_NO_MEMORY : STATUS_OK;
    return copy;
}

static struct node *taken_out(const struct node *node, int place, Status *status) {
    if (place == 0) {
        return use(node->next);
    }
    struct node *rest = taken_out(node->next, place - 1, status);
    struct node *copy = *status == STATUS_OK ? new_node(node->value, rest) : NULL;
    *status = copy == NULL ? STATUS_NO_MEMORY : STATUS_OK;
    return copy;
}

static Status finish(PersistentList *list, struct node *head, int size, Status status) {
    list->head = head;
    list->size = status == STATUS_OK ? size : 0;
    return status;
}

/** Best O(1), average and worst O(n). */
Status with_value(const PersistentList *old, int place, const void *value, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = changed(old->head, place, value, &status);
    return finish(list, head, old->size, status);
}

/** All from the place on come behind the new value. Best O(1), average and worst O(n). */
Status with_inserted(const PersistentList *old, int place, const void *value, PersistentList *list) {
    create(list);
    if (place < 0 || place > old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = inserted(old->head, place, value, &status);
    return finish(list, head, old->size + 1, status);
}

/** Best O(1), average and worst O(n). */
Status without(const PersistentList *old, int place, PersistentList *list) {
    create(list);
    if (place < 0 || place >= old->size) {
        return STATUS_NO_SUCH_PLACE;
    }
    Status status = STATUS_OK;
    struct node *head = taken_out(old->head, place, &status);
    return finish(list, head, old->size - 1, status);
}
