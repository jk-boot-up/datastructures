/** The skip list's operations, written recursively: one call for each move forward or down. */
#include "skip_list.h"

#include <stdlib.h>

static struct node *new_node(const void *key, const void *value, int levels) {
    struct node *node = calloc(1, sizeof *node + (size_t) levels * sizeof node->forward[0]);
    if (node != NULL) {
        node->key = key;
        node->value = value;
        node->levels = levels;
    }
    return node;
}

Status create(SkipList *list, Coin coin, CompareFn compare) {
    list->head = new_node(NULL, NULL, MAX_LEVEL);
    list->level = 1;
    list->size = 0;
    list->coin = coin;
    list->compare = compare;
    return list->head == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

/** Frees every node, along the bottom level, where they all are. */
void destroy(SkipList *list) {
    while (list->head != NULL) {
        struct node *next = list->head->forward[0];
        free(list->head);
        list->head = next;
    }
    list->size = 0;
}

static int is_before(const SkipList *list, const struct node *node, const void *key) {
    return node != NULL && list->compare(node->key, key) < 0;
}

static int holds(const SkipList *list, const struct node *node, const void *key) {
    return node != NULL && list->compare(node->key, key) == 0;
}

/** The first node on the bottom level whose key is not smaller. */
static struct node *seek(const SkipList *list, const struct node *x, int i, const void *key) {
    if (is_before(list, x->forward[i], key)) {
        return seek(list, x->forward[i], i, key);       /* forward on this level */
    }
    if (i > 0) {
        return seek(list, x, i - 1, key);               /* down one level */
    }
    return x->forward[0];                               /* base case: nowhere further to go */
}

/** Search. Best O(1), average O(log n), worst O(n). */
Status find(const SkipList *list, const void *key, const void **value) {
    struct node *node = seek(list, list->head, list->level - 1, key);
    if (!holds(list, node, key)) {
        return STATUS_NOT_FOUND;
    }
    *value = node->value;
    return STATUS_OK;
}

/** How many levels the coin gives a new node: 1, and one more for every head in a row. */
int toss_for_levels(SkipList *list) {
    int levels = 1;
    while (levels < MAX_LEVEL && heads(&list->coin)) {
        levels++;
    }
    return levels;
}

/** Links the node in on level i and every level below it that it is on. */
static void link_in(const SkipList *list, struct node *x, int i, struct node *node) {
    if (is_before(list, x->forward[i], node->key)) {
        link_in(list, x->forward[i], i, node);
        return;
    }
    if (i < node->levels) {
        node->forward[i] = x->forward[i];               /* first the new node points on */
        x->forward[i] = node;                           /* then the node before it points to it */
    }
    if (i > 0) {
        link_in(list, x, i - 1, node);
    }
}

/** Insertion, on 1 to MAX_LEVEL levels. The same key twice is refused. Average O(log n), worst O(n). */
Status insert(SkipList *list, const void *key, const void *value, int levels) {
    if (holds(list, seek(list, list->head, list->level - 1, key), key)) {
        return STATUS_DUPLICATE;
    }
    struct node *node = new_node(key, value, levels);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    if (levels > list->level) {
        list->level = levels;
    }
    link_in(list, list->head, list->level - 1, node);
    list->size++;
    return STATUS_OK;
}

/** Takes the key's node off level i and every level below, and returns it, or NULL. */
static struct node *unlink_key(const SkipList *list, struct node *x, int i, const void *key) {
    struct node *found = NULL;
    if (is_before(list, x->forward[i], key)) {
        return unlink_key(list, x->forward[i], i, key);
    }
    if (holds(list, x->forward[i], key)) {
        found = x->forward[i];
        x->forward[i] = found->forward[i];
    }
    return i > 0 ? unlink_key(list, x, i - 1, key) : found;
}

/** Deletion: unlinks the node from every level it is on, and frees it. Average O(log n), worst O(n). */
Status delete_key(SkipList *list, const void *key) {
    struct node *node = unlink_key(list, list->head, list->level - 1, key);
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    free(node);
    list->size--;
    while (list->level > 1 && list->head->forward[list->level - 1] == NULL) {
        list->level--;
    }
    return STATUS_OK;
}
