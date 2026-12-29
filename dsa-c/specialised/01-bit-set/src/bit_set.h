/**
 * A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set.
 *
 * The bits are packed into numbers of 64 bits. So one step of the computer can work on 64 of them at once.
 */
#ifndef BIT_SET_H
#define BIT_SET_H

#include <stdint.h>

typedef enum {
    STATUS_OK,
    STATUS_NO_SUCH_NUMBER,
    STATUS_BAD_SIZE,
    STATUS_NO_MEMORY
} Status;

typedef struct {
    uint64_t *words;
    int word_count;
    int size;
} BitSet;

Status create(BitSet *set, int size);
void   destroy(BitSet *set);
int    contains(const BitSet *set, int number);         /* 0 for a number outside */
Status add(BitSet *set, int number);
Status take_out(BitSet *set, int number);
int    count(const BitSet *set);
int    next_free(const BitSet *set, int from);          /* or -1 */
int    first_free_pair(const BitSet *set);              /* or -1 */
Status add_all(BitSet *set, const BitSet *other);
Status keep_common(BitSet *set, const BitSet *other);

#endif
