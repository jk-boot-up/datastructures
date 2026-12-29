/** The bits of a Bloom filter. */
#include "bloom_filter.h"

#include <stdlib.h>

unsigned hash_string(const void *element) {
    unsigned hash = 0;
    for (const char *letter = element; *letter != '\0'; letter++) {
        hash = 31 * hash + (unsigned char) *letter;
    }
    return hash;
}

Status create(BloomFilter *filter, int size, int hashes, HashFn hash) {
    filter->words = NULL;
    if (size < 1 || hashes < 1) {
        return STATUS_BAD_SIZE;
    }
    filter->size = size;
    filter->hashes = hashes;
    filter->hash = hash;
    filter->words = calloc(((size_t) size + 63) / 64, sizeof *filter->words);
    return filter->words == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(BloomFilter *filter) {
    free(filter->words);
    filter->words = NULL;
}

int is_on(const BloomFilter *filter, int place) {
    return filter->words[place / 64] >> place % 64 & 1;
}

/** One of the places of an element. The hash is mixed well, and in another way for each number, so it looks like chance. */
int place_of(const BloomFilter *filter, const void *element, int number) {
    uint32_t h = filter->hash(element) + (uint32_t) number * 0x9e3779b9u;
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return (int) ((h ^ h >> 16) % (uint32_t) filter->size);
}

/** Turns the bits of an element on. O(k) for k places. */
void add(BloomFilter *filter, const void *element) {
    for (int i = 0; i < filter->hashes; i++) {
        int place = place_of(filter, element, i);
        filter->words[place / 64] |= (uint64_t) 1 << place % 64;
    }
}

/** Best O(1), when the first bit is off, and worst O(k) for k places. */
int might_contain(const BloomFilter *filter, const void *element) {
    for (int i = 0; i < filter->hashes; i++) {
        if (!is_on(filter, place_of(filter, element, i))) {
            return 0;
        }
    }
    return 1;
}
