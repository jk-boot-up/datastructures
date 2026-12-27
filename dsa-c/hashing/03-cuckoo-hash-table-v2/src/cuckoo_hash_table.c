/** The cuckoo hash table's operations: two looks to search, and pushing out to insert. */
#include "cuckoo_hash_table.h"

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

/** Two rows in one block: row 1 starts where row 0 ends. */
static Status make_rows(CuckooHashTable *table, int capacity) {
    Slot *block = calloc(2 * (size_t) capacity, sizeof *block);     /* calloc: every key starts as NULL */
    if (block == NULL) {
        return STATUS_NO_MEMORY;
    }
    table->rows[0] = block;
    table->rows[1] = block + capacity;
    table->capacity = capacity;
    return STATUS_OK;
}

Status create(CuckooHashTable *table, HashFn hash, EqualFn equal) {
    table->rows[0] = table->rows[1] = NULL;
    table->capacity = table->size = 0;
    table->hash = hash;
    table->equal = equal;
    return make_rows(table, 8);
}

void destroy(CuckooHashTable *table) {
    free(table->rows[0]);
    table->rows[0] = table->rows[1] = NULL;
    table->capacity = table->size = 0;
}

static unsigned hash_of(const CuckooHashTable *table, const void *key) {
    return table->hash(key);
}

/** The slot of a row that holds the key, or NULL. */
static Slot *holds(const CuckooHashTable *table, int row, const void *key) {
    Slot *slot = &table->rows[row][slot_of(table, row, key)];
    return slot->key != NULL && table->equal(slot->key, key) ? slot : NULL;
}

/** The key's slot in row 0 or row 1. Row 1 scrambles the hash first, so its slot is unrelated to row 0's. */
int slot_of(const CuckooHashTable *table, int row, const void *key) {
    unsigned h = hash_of(table, key);
    if (row == 1) {
        h = h * 0x9E3779B1u >> 15;
    }
    return (int) (h % (unsigned) table->capacity);
}

/** Search. Two looks at most: O(1) in every case. */
Status get(const CuckooHashTable *table, const void *key, const void **value) {
    for (int row = 0; row < 2; row++) {
        const Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            *value = slot->value;
            return STATUS_OK;
        }
    }
    return STATUS_NOT_FOUND;
}

/**
 * Puts the entry in its slot, and whatever it pushes out in the other row, and so on. Returns 0 when that
 * does not end; *entry is then the one left over.
 */
static int place(CuckooHashTable *table, Slot *entry) {
    for (int move = 0; move <= MOST_MOVES; move++) {
        int row = move % 2;
        Slot *slot = &table->rows[row][slot_of(table, row, entry->key)];
        Slot pushed_out = *slot;
        *slot = *entry;
        *entry = pushed_out;
        if (entry->key == NULL) {
            return 1;                           /* the slot was free, so nothing was pushed out */
        }
    }
    return 0;
}

/** Doubles both rows, as often as it takes for every entry to find a slot. O(n). */
static Status grow(CuckooHashTable *table) {
    Slot *old = table->rows[0];
    int old_slots = 2 * table->capacity, all_placed = 0;
    for (int capacity = 2 * table->capacity; !all_placed; capacity *= 2) {
        Slot *failed_try = table->rows[0] == old ? NULL : table->rows[0];
        if (make_rows(table, capacity) != STATUS_OK) {
            free(failed_try);
            table->rows[0] = old;               /* no memory: back to how it was */
            table->rows[1] = old + old_slots / 2;
            table->capacity = old_slots / 2;
            return STATUS_NO_MEMORY;
        }
        free(failed_try);
        all_placed = 1;
        for (int i = 0; i < old_slots && all_placed; i++) {
            Slot entry = old[i];
            all_placed = entry.key == NULL || place(table, &entry);
        }
    }
    free(old);
    return STATUS_OK;
}

/** Insertion, or replacement when the key is there. O(1) on average, O(n) when the rows must grow. */
Status put(CuckooHashTable *table, const void *key, const void *value) {
    int same_hash = 0;
    for (int row = 0; row < 2; row++) {
        Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            slot->value = value;
            return STATUS_REPLACED;
        }
        slot = &table->rows[row][slot_of(table, row, key)];
        same_hash += slot->key != NULL && hash_of(table, slot->key) == hash_of(table, key);
    }
    if (same_hash == 2) {
        return STATUS_SAME_HASH;
    }
    Slot entry = {key, value};
    while (!place(table, &entry)) {
        if (grow(table) != STATUS_OK) {
            return STATUS_NO_MEMORY;            /* the entry left over is lost: the caller must stop here */
        }
    }
    table->size++;
    return STATUS_OK;
}

/** Deletion: empties the slot. O(1) in every case. */
Status delete_key(CuckooHashTable *table, const void *key) {
    for (int row = 0; row < 2; row++) {
        Slot *slot = holds(table, row, key);
        if (slot != NULL) {
            *slot = (Slot) {NULL, NULL};
            table->size--;
            return STATUS_OK;
        }
    }
    return STATUS_NOT_FOUND;
}
