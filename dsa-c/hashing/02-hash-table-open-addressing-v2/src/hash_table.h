/**
 * A hash table with open addressing: every entry sits in the array itself, with no lists.
 *
 * The hash gives a key's home slot. If another key is there, the next slot is tried, and the next,
 * going round from the end to the beginning: linear probing. A search follows the same path and stops
 * at a slot that has never been used. A deleted entry therefore leaves a marker, so that searches walk
 * on past it. When 3 of every 4 slots are taken or marked, the table is rebuilt without markers.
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

/** SLOT_EMPTY is 0, never used since the last rebuild; SLOT_LEFT is the marker of a deleted entry. */
typedef enum {
    SLOT_EMPTY,
    SLOT_TAKEN,
    SLOT_LEFT
} SlotState;

/** Turns a key into a number. Equal keys must give equal numbers. */
typedef unsigned (*HashFn)(const void *key);

/** True (not 0) when two keys are equal. */
typedef int (*EqualFn)(const void *a, const void *b);

typedef struct {
    const void *key;
    const void *value;
    SlotState state;
} Slot;

typedef struct {
    Slot *slots;
    int capacity;
    int size;                   /* slots that are taken */
    int used;                   /* slots that are taken or marked */
    HashFn hash;
    EqualFn equal;
} HashTable;

unsigned hash_string(const void *key);
int    equal_strings(const void *a, const void *b);
Status create(HashTable *table, HashFn hash, EqualFn equal);
void   destroy(HashTable *table);
int    home_of(const HashTable *table, const void *key);
int    slot_of(const HashTable *table, const void *key);     /* the slot that holds the key, or -1 */
Status get(const HashTable *table, const void *key, const void **value);
Status put(HashTable *table, const void *key, const void *value);
Status delete_key(HashTable *table, const void *key);

#endif
