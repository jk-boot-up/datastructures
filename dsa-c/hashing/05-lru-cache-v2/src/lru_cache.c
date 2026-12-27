/** The cache's operations: a hash table to find an entry, and a doubly linked list to keep the order of use. */
#include "lru_cache.h"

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

Status create(LruCache *cache, int capacity, HashFn hash, EqualFn equal) {
    *cache = (LruCache) {.capacity = capacity, .hash = hash, .equal = equal};
    if (capacity < 1) {
        return STATUS_BAD_CAPACITY;
    }
    cache->buckets = calloc(2 * (size_t) capacity, sizeof *cache->buckets);
    return cache->buckets == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(LruCache *cache) {
    while (cache->newest != NULL) {
        struct entry *next = cache->newest->older;
        free(cache->newest);
        cache->newest = next;
    }
    free(cache->buckets);
    cache->buckets = NULL;
    cache->oldest = NULL;
    cache->size = 0;
}

int bucket_of(const LruCache *cache, const void *key) {
    return (int) (cache->hash(key) % (2 * (unsigned) cache->capacity));
}

static struct entry *find(const LruCache *cache, const void *key) {
    struct entry *entry = cache->buckets[bucket_of(cache, key)];
    while (entry != NULL && !cache->equal(entry->key, key)) {
        entry = entry->next_in_chain;
    }
    return entry;
}

/** Takes an entry out of the line: its two neighbours are linked to each other. O(1). */
static void unlink_entry(LruCache *cache, struct entry *entry) {
    if (entry->newer == NULL) {
        cache->newest = entry->older;
    } else {
        entry->newer->older = entry->older;
    }
    if (entry->older == NULL) {
        cache->oldest = entry->newer;
    } else {
        entry->older->newer = entry->newer;
    }
}

static void link_as_newest(LruCache *cache, struct entry *entry) {
    entry->newer = NULL;
    entry->older = cache->newest;
    if (cache->newest == NULL) {
        cache->oldest = entry;
    } else {
        cache->newest->newer = entry;
    }
    cache->newest = entry;
}

static void drop_oldest(LruCache *cache) {
    struct entry *gone = cache->oldest;
    struct entry **link = &cache->buckets[bucket_of(cache, gone->key)];
    while (*link != gone) {
        link = &(*link)->next_in_chain;
    }
    *link = gone->next_in_chain;
    unlink_entry(cache, gone);
    free(gone);
    cache->size--;
}

/** Search. Average O(1), worst O(n). */
Status get(LruCache *cache, const void *key, const void **value) {
    struct entry *entry = find(cache, key);
    if (entry == NULL) {
        return STATUS_MISS;
    }
    unlink_entry(cache, entry);
    link_as_newest(cache, entry);
    *value = entry->value;
    return STATUS_OK;
}

/** Insertion, or replacement when the key is there. Average O(1), worst O(n). */
Status put(LruCache *cache, const void *key, const void *value) {
    struct entry *entry = find(cache, key);
    if (entry != NULL) {
        entry->value = value;
        unlink_entry(cache, entry);
        link_as_newest(cache, entry);
        return STATUS_OK;
    }
    entry = malloc(sizeof *entry);
    if (entry == NULL) {
        return STATUS_NO_MEMORY;
    }
    if (cache->size == cache->capacity) {
        drop_oldest(cache);
    }
    int b = bucket_of(cache, key);
    entry->key = key;
    entry->value = value;
    entry->next_in_chain = cache->buckets[b];
    cache->buckets[b] = entry;
    link_as_newest(cache, entry);
    cache->size++;
    return STATUS_OK;
}
