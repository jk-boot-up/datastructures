/** The hash table's operations: linear probing, markers for deleted entries, and rebuilding. */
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

Status create(HashTable *table, HashFn hash, EqualFn equal) {
    table->capacity = 8;
    table->size = table->used = 0;
    table->slots = calloc(8, sizeof *table->slots);     /* calloc: every slot starts as SLOT_EMPTY, which is 0 */
    table->hash = hash;
    table->equal = equal;
    return table->slots == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(HashTable *table) {
    free(table->slots);
    table->slots = NULL;
    table->capacity = table->size = table->used = 0;
}

/** The slot where the search for a key begins: its hash modulo the capacity. */
int home_of(const HashTable *table, const void *key) {
    return (int) (table->hash(key) % (unsigned) table->capacity);
}

/** There is always an empty slot, so the walk ends. */
int slot_of(const HashTable *table, const void *key) {
    int i = home_of(table, key);
    while (table->slots[i].state != SLOT_EMPTY) {
        if (table->slots[i].state == SLOT_TAKEN && table->equal(table->slots[i].key, key)) {
            return i;
        }
        i = (i + 1) % table->capacity;          /* after the last slot comes slot 0 */
    }
    return -1;
}

/** Search. Best and average O(1), worst O(n). */
Status get(const HashTable *table, const void *key, const void **value) {
    int i = slot_of(table, key);
    if (i < 0) {
        return STATUS_NOT_FOUND;
    }
    *value = table->slots[i].value;
    return STATUS_OK;
}

/** Puts a new key in the first slot from its home that holds no entry; a marker can be used again. */
static void place(HashTable *table, const void *key, const void *value) {
    int i = home_of(table, key);
    while (table->slots[i].state == SLOT_TAKEN) {
        i = (i + 1) % table->capacity;
    }
    if (table->slots[i].state == SLOT_EMPTY) {
        table->used++;
    }
    table->slots[i] = (Slot) {key, value, SLOT_TAKEN};
    table->size++;
}

/** Moves every entry to a fresh array, bigger if it is needed, and leaves the markers behind. O(n). */
static Status rebuild(HashTable *table, int capacity) {
    Slot *old = table->slots;
    int old_capacity = table->capacity;
    Slot *fresh = calloc((size_t) capacity, sizeof *fresh);
    if (fresh == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->slots = fresh;
    table->capacity = capacity;
    table->size = table->used = 0;
    for (int i = 0; i < old_capacity; i++) {
        if (old[i].state == SLOT_TAKEN) {
            place(table, old[i].key, old[i].value);
        }
    }
    free(old);
    return STATUS_OK;
}

/** Insertion, or replacement when the key is there. Average O(1), worst O(n). */
Status put(HashTable *table, const void *key, const void *value) {
    int i = slot_of(table, key);
    if (i >= 0) {
        table->slots[i].value = value;
        return STATUS_REPLACED;
    }
    if (4 * (table->used + 1) > 3 * table->capacity) {
        int capacity = 2 * table->size >= table->capacity ? 2 * table->capacity : table->capacity;
        if (rebuild(table, capacity) != STATUS_OK) {
            return STATUS_NO_MEMORY;
        }
    }
    place(table, key, value);
    return STATUS_OK;
}

/** Deletion: the slot keeps a marker. Average O(1), worst O(n). */
Status delete_key(HashTable *table, const void *key) {
    int i = slot_of(table, key);
    if (i < 0) {
        return STATUS_NOT_FOUND;
    }
    table->slots[i] = (Slot) {NULL, NULL, SLOT_LEFT};
    table->size--;
    return STATUS_OK;
}
