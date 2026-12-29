/** Working with the bits of a set. */
#include "bit_set.h"

#include <stdlib.h>

Status create(BitSet *set, int size) {
    set->words = NULL;
    set->size = set->word_count = 0;
    if (size < 0) {
        return STATUS_BAD_SIZE;
    }
    int word_count = size / 64 + (size % 64 > 0);
    set->words = calloc((size_t) word_count + 1, sizeof *set->words);
    if (set->words == NULL) {
        return STATUS_NO_MEMORY;
    }
    set->size = size;
    set->word_count = word_count;
    return STATUS_OK;
}

void destroy(BitSet *set) {
    free(set->words);
    set->words = NULL;
    set->size = set->word_count = 0;
}

static int is_inside(const BitSet *set, int number) {
    return number >= 0 && number < set->size;
}

/** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
int contains(const BitSet *set, int number) {
    return is_inside(set, number) && (set->words[number / 64] >> number % 64 & 1);
}

/** Turns the bit on. O(1). */
Status add(BitSet *set, int number) {
    if (!is_inside(set, number)) {
        return STATUS_NO_SUCH_NUMBER;
    }
    set->words[number / 64] |= (uint64_t) 1 << number % 64;
    return STATUS_OK;
}

/** Turns the bit off. O(1). */
Status take_out(BitSet *set, int number) {
    if (!is_inside(set, number)) {
        return STATUS_NO_SUCH_NUMBER;
    }
    set->words[number / 64] &= ~((uint64_t) 1 << number % 64);
    return STATUS_OK;
}

/** How many bits are on. O(n / 64 + k) for k bits that are on. */
int count(const BitSet *set) {
    int count = 0;
    for (int w = 0; w < set->word_count; w++) {
        for (uint64_t word = set->words[w]; word != 0; word &= word - 1) {      /* turns the last bit that is on off */
            count++;
        }
    }
    return count;
}

/** The bits of a word turned around, and off behind the end of the set. */
static uint64_t free_bits(const BitSet *set, int w) {
    uint64_t free = ~set->words[w];
    return w == set->size / 64 ? free & (((uint64_t) 1 << set->size % 64) - 1) : free;
}

static int lowest(uint64_t word) {
    int place = 0;
    while ((word >> place & 1) == 0) {
        place++;
    }
    return place;
}

/** The first number from here on that is not in the set. O(n / 64) at worst: a full word is one step. */
int next_free(const BitSet *set, int from) {
    for (int w = from / 64; w < set->word_count; w++) {
        uint64_t free = free_bits(set, w);
        if (w == from / 64) {
            free &= ~(uint64_t) 0 << from % 64;         /* leave out what comes before */
        }
        if (free != 0) {
            return 64 * w + lowest(free);
        }
    }
    return -1;
}

/** The first number that is not in the set, and neither is the next one. O(n / 64) at worst. */
int first_free_pair(const BitSet *set) {
    for (int w = 0; w < set->word_count; w++) {
        uint64_t free = free_bits(set, w), next = free >> 1;            /* everybody looks at the neighbour */
        if (w + 1 < set->word_count) {
            next |= free_bits(set, w + 1) << 63;
        }
        if ((free & next) != 0) {
            return 64 * w + lowest(free & next);
        }
    }
    return -1;
}

/** Adds all numbers of another set of the same size. O(n / 64). */
Status add_all(BitSet *set, const BitSet *other) {
    if (other->size != set->size) {
        return STATUS_BAD_SIZE;
    }
    for (int w = 0; w < set->word_count; w++) {
        set->words[w] |= other->words[w];
    }
    return STATUS_OK;
}

/** Keeps only the numbers that are in both sets. O(n / 64). */
Status keep_common(BitSet *set, const BitSet *other) {
    if (other->size != set->size) {
        return STATUS_BAD_SIZE;
    }
    for (int w = 0; w < set->word_count; w++) {
        set->words[w] &= other->words[w];
    }
    return STATUS_OK;
}
