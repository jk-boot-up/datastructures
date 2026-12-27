/**
 * A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.
 *
 * The hash function turns a key into a number, and the remainder after dividing by the number of
 * buckets gives the bucket. Keys that land in the same bucket share a chain, searched one node at a
 * time. With more than 3 entries for every 4 buckets the table doubles, so the chains stay short: O(1) on
 * average. If every key landed in one bucket it would be one long list: O(n).
 *
 * Chains are walked recursively: look at one node, then call the same function for the rest.
 *
 * The table stores the addresses of keys and values, which the caller keeps.
 */
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

typedef enum {
    STATUS_OK,
    STATUS_REPLACED,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** Turns a key into a number. Equal keys must give equal numbers. */
typedef unsigned (*HashFn)(const void *key);

/** True (not 0) when two keys are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

struct node {
    const void *key;
    const void *value;
    struct node *next;
};

typedef struct {
    struct node **buckets;
    int capacity;               /* the number of buckets */
    int size;
    HashFn hash;
    EqualFn equal;
} HashTable;

unsigned hash_string(const void *key);
int    equal_strings(const void *a, const void *b);
Status create(HashTable *table, HashFn hash, EqualFn equal);
void   destroy(HashTable *table);
int    bucket_of(const HashTable *table, const void *key);
Status get(const HashTable *table, const void *key, const void **value);
Status put(HashTable *table, const void *key, const void *value);
Status delete_key(HashTable *table, const void *key);

#endif
