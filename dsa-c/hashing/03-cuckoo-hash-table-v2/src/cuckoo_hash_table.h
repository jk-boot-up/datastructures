/**
 * A cuckoo hash table: two rows of slots, and every key has exactly one possible slot in each row.
 *
 * A search looks in those two slots and nowhere else, so it is O(1) in the worst case, not only on
 * average. An insertion takes the key's slot in the first row. If an entry is there it is pushed out, as
 * a cuckoo pushes an egg out of a nest, and goes to its slot in the other row, where it may push out
 * another. When that goes on too long, both rows are doubled and every entry is placed again.
 *
 * The table stores the addresses of keys and values, which the caller keeps.
 */
#ifndef CUCKOO_HASH_TABLE_H
#define CUCKOO_HASH_TABLE_H

/** After this many entries have been pushed out, the insertion is taken to be going round in circles. */
enum { MOST_MOVES = 32 };

typedef enum {
    STATUS_OK,
    STATUS_REPLACED,
    STATUS_NOT_FOUND,
    STATUS_SAME_HASH,           /* a third key with one hash: three keys cannot share two slots */
    STATUS_NO_MEMORY
} Status;

/** Turns a key into a number. Equal keys must give equal numbers. */
typedef unsigned (*HashFn)(const void *key);

/** True (not 0) when two keys are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

typedef struct {
    const void *key;                     /* NULL in a free slot */
    const void *value;
} Slot;

typedef struct {
    Slot *rows[2];
    int capacity;               /* slots in each row */
    int size;
    HashFn hash;
    EqualFn equal;
} CuckooHashTable;

unsigned hash_string(const void *key);
int    equal_strings(const void *a, const void *b);
Status create(CuckooHashTable *table, HashFn hash, EqualFn equal);
void   destroy(CuckooHashTable *table);
int    slot_of(const CuckooHashTable *table, int row, const void *key);
Status get(const CuckooHashTable *table, const void *key, const void **value);
Status put(CuckooHashTable *table, const void *key, const void *value);
Status delete_key(CuckooHashTable *table, const void *key);

#endif
