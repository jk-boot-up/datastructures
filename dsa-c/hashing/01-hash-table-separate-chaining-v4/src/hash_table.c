/** The hash table's operations, with every chain walked recursively. */
#include "hash_table.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
unsigned hash_string(const void *key) {
    unsigned h = 0;
    for (const char *c = key; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}

int equal_strings(const void *a, const void *b) {
    return strcmp(a, b) == 0;
}

static int same(const HashTable *table, const void *a, const void *b) {
    return table->equal(a, b);
}

Status create(HashTable *table, HashFn hash, EqualFn equal) {
    table->capacity = 8;
    table->size = 0;
    table->buckets = calloc(8, sizeof *table->buckets);     /* calloc: every chain starts as NULL */
    table->hash = hash;
    table->equal = equal;
    return table->buckets == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(HashTable *table) {
    for (int b = 0; b < table->capacity; b++) {
        while (table->buckets[b] != NULL) {
            struct node *next = table->buckets[b]->next;
            free(table->buckets[b]);
            table->buckets[b] = next;
        }
    }
    free(table->buckets);
    table->buckets = NULL;
    table->capacity = table->size = 0;
}

/** The bucket a key belongs in: the hash modulo the number of buckets. */
int bucket_of(const HashTable *table, const void *key) {
    return (int) (table->hash(key) % (unsigned) table->capacity);
}

/** The address of the pointer to the key's node, or of the NULL at the end of its chain. */
static struct node **find(const HashTable *table, struct node **link, const void *key) {
    if (*link == NULL || same(table, (*link)->key, key)) {      /* base cases: the end, or found */
        return link;
    }
    return find(table, &(*link)->next, key);
}

/** Search. Best and average O(1), worst O(n). */
Status get(const HashTable *table, const void *key, const void **value) {
    const struct node *node = *find(table, &table->buckets[bucket_of(table, key)], key);
    if (node == NULL) {
        return STATUS_NOT_FOUND;
    }
    *value = node->value;
    return STATUS_OK;
}

static void move(HashTable *table, struct node *node) {
    int b = bucket_of(table, node->key);
    node->next = table->buckets[b];
    table->buckets[b] = node;
}

static void move_chain(HashTable *table, struct node *node) {
    if (node == NULL) {
        return;
    }
    struct node *next = node->next;
    move(table, node);
    move_chain(table, next);
}

/** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
static Status grow(HashTable *table) {
    struct node **old = table->buckets;
    int old_capacity = table->capacity;
    struct node **bigger = calloc(2 * (size_t) old_capacity, sizeof *bigger);
    if (bigger == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->buckets = bigger;
    table->capacity = 2 * old_capacity;
    for (int b = 0; b < old_capacity; b++) {
        move_chain(table, old[b]);
    }
    free(old);
    return STATUS_OK;
}

/** Insertion, or replacement when the key is there. Average O(1), worst O(n). */
Status put(HashTable *table, const void *key, const void *value) {
    struct node *node = *find(table, &table->buckets[bucket_of(table, key)], key);
    if (node != NULL) {
        node->value = value;
        return STATUS_REPLACED;
    }
    if (4 * (table->size + 1) > 3 * table->capacity && grow(table) != STATUS_OK) {
        return STATUS_NO_MEMORY;
    }
    node = malloc(sizeof *node);
    if (node == NULL) {
        return STATUS_NO_MEMORY;
    }
    node->key = key;
    node->value = value;
    move(table, node);                          /* the new node goes first in its chain */
    table->size++;
    return STATUS_OK;
}

/** Deletion: whatever pointed at the node now points past it. Average O(1), worst O(n). */
Status delete_key(HashTable *table, const void *key) {
    struct node **link = find(table, &table->buckets[bucket_of(table, key)], key);
    struct node *gone = *link;
    if (gone == NULL) {
        return STATUS_NOT_FOUND;
    }
    *link = gone->next;
    free(gone);
    table->size--;
    return STATUS_OK;
}
