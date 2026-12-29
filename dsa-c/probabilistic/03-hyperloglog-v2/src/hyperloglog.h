/**
 * Tells about how many different elements there were, from one small number in each of a few drawers.
 *
 * The hash of an element is like a row of coin tosses. Its first bits pick a drawer. Then the zeros before the first
 * one are counted, and the drawer keeps the largest place of a first one that it has seen. Many zeros in a row are rare,
 * so a large number tells that many different elements have come. An element that comes again changes nothing.
 *
 * It works for any type of element: it only needs a function that makes a hash of one.
 */
#ifndef HYPERLOGLOG_H
#define HYPERLOGLOG_H

#include <stdint.h>

typedef enum {
    STATUS_OK,
    STATUS_BAD_SIZE,
    STATUS_NO_MEMORY
} Status;

typedef unsigned (*HashFn)(const void *element);

typedef struct {
    unsigned char *drawers;
    int count;                      /* how many drawers there are */
    int bits;                       /* so many bits of the hash pick the drawer */
    HashFn hash;
} HyperLogLog;

/* Start at 0, then for each letter multiply by 31 and add the letter's code. */
unsigned hash_string(const void *element);

/* From 4 to 16 bits; there are 2 to the power of bits drawers. */
Status   create(HyperLogLog *counter, int bits, HashFn hash);
void     destroy(HyperLogLog *counter);
uint32_t mixed_hash(const HyperLogLog *counter, const void *element);
void     add(HyperLogLog *counter, const void *element);
long     estimate(const HyperLogLog *counter);          /* about how many different elements there were */
Status   merge(HyperLogLog *counter, const HyperLogLog *other);

#endif
