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

typedef struct {
    const char *key;                     /* NULL in a free slot */
    const char *value;
} Slot;

typedef struct {
    Slot *rows[2];
    int capacity;               /* slots in each row */
    int size;
} CuckooHashTable;

unsigned hash_string(const char *key);
Status create(CuckooHashTable *table);
void   destroy(CuckooHashTable *table);
int    slot_of(const CuckooHashTable *table, int row, const char *key);
Status get(const CuckooHashTable *table, const char *key, const char **value);
Status put(CuckooHashTable *table, const char *key, const char *value);
Status delete_key(CuckooHashTable *table, const char *key);

#endif
