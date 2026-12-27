/**
 * A cache that holds a fixed number of entries and, when it is full, drops the least recently used one.
 *
 * Two structures share the same entries. A hash table finds an entry by its key in one step on average. A
 * doubly linked list keeps the entries in order of use, so an entry that is used can be unlinked from the
 * middle and put at the newest end, and the oldest dropped, each in one step. Neither alone would do: the
 * table has no order, and the list has no quick way to find a key.
 *
 * The cache stores the addresses of keys and values, which the caller keeps.
 */
#ifndef LRU_CACHE_H
#define LRU_CACHE_H

typedef enum {
    STATUS_OK,
    STATUS_MISS,
    STATUS_BAD_CAPACITY,
    STATUS_NO_MEMORY
} Status;

/** Turns a key into a number. Equal keys must give equal numbers. */
typedef unsigned (*HashFn)(const void *key);

/** True (not 0) when two keys are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

/** One entry. It is in two lists at once: its bucket's chain, and the line from newest to oldest. */
struct entry {
    const void *key;
    const void *value;
    struct entry *next_in_chain;
    struct entry *newer;
    struct entry *older;
};

typedef struct {
    struct entry **buckets;     /* 2 x capacity of them: the cache never holds more, so they never grow */
    int capacity;
    int size;
    struct entry *newest;
    struct entry *oldest;
    HashFn hash;
    EqualFn equal;
} LruCache;

unsigned hash_string(const void *key);
int    equal_strings(const void *a, const void *b);
Status create(LruCache *cache, int capacity, HashFn hash, EqualFn equal);
void   destroy(LruCache *cache);
int    bucket_of(const LruCache *cache, const void *key);
Status get(LruCache *cache, const void *key, const void **value);             /* the entry becomes the newest */
Status put(LruCache *cache, const void *key, const void *value);              /* when full, the oldest entry goes */

#endif
