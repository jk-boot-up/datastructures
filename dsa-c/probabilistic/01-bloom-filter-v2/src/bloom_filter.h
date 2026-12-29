/**
 * A row of bits that remembers which elements it has seen, without storing a single one of them.
 *
 * Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of
 * its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may
 * also have been turned on by others.
 *
 * The filter works for any type of element: it only needs a function that makes a hash of one.
 */
#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

#include <stdint.h>

typedef enum {
    STATUS_OK,
    STATUS_BAD_SIZE,
    STATUS_NO_MEMORY
} Status;

typedef unsigned (*HashFn)(const void *element);

typedef struct {
    uint64_t *words;                /* the bits, 64 in each number */
    int size;                       /* how many bits there are */
    int hashes;                     /* how many places each element gets */
    HashFn hash;
} BloomFilter;

/* Start at 0, then for each letter multiply by 31 and add the letter's code. */
unsigned hash_string(const void *element);

Status create(BloomFilter *filter, int size, int hashes, HashFn hash);
void   destroy(BloomFilter *filter);
int    is_on(const BloomFilter *filter, int place);
void   add(BloomFilter *filter, const void *element);
int    might_contain(const BloomFilter *filter, const void *element);        /* 0: certainly not, 1: probably */
int    place_of(const BloomFilter *filter, const void *element, int number);

#endif
