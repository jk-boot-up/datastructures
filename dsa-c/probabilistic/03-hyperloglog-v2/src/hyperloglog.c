/** Noting elements in the drawers, and telling how many there were. */
#include "hyperloglog.h"

#include <stdlib.h>

unsigned hash_string(const void *element) {
    unsigned hash = 0;
    for (const char *letter = element; *letter != '\0'; letter++) {
        hash = 31 * hash + (unsigned char) *letter;
    }
    return hash;
}

Status create(HyperLogLog *counter, int bits, HashFn hash) {
    counter->drawers = NULL;
    if (bits < 4 || bits > 16) {
        return STATUS_BAD_SIZE;
    }
    counter->bits = bits;
    counter->count = 1 << bits;
    counter->hash = hash;
    counter->drawers = calloc((size_t) counter->count, 1);
    return counter->drawers == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(HyperLogLog *counter) {
    free(counter->drawers);
    counter->drawers = NULL;
}

/** The hash of an element, with all bits mixed well, so that each looks like the toss of a coin. */
uint32_t mixed_hash(const HyperLogLog *counter, const void *element) {
    uint32_t h = counter->hash(element);
    h = (h ^ h >> 16) * 0x7feb352du;
    h = (h ^ h >> 15) * 0x846ca68bu;
    return h ^ h >> 16;
}

/** Notes an element. O(1). */
void add(HyperLogLog *counter, const void *element) {
    uint32_t hash = mixed_hash(counter, element), rest = hash << counter->bits;
    unsigned char *drawer = &counter->drawers[hash >> (32 - counter->bits)];
    int place = 1;                          /* the place of the first one behind the bits for the drawer */
    while (place <= 32 - counter->bits && rest >> 31 == 0) {
        rest <<= 1;
        place++;
    }
    if (place > *drawer) {
        *drawer = (unsigned char) place;
    }
}

/** O(m) for m drawers. */
long estimate(const HyperLogLog *counter) {
    int m = counter->count, empty = 0;
    double sum = 0;
    for (int i = 0; i < m; i++) {
        sum += 1.0 / (double) ((uint64_t) 1 << counter->drawers[i]);
        empty += counter->drawers[i] == 0;
    }
    double alpha = m == 16 ? 0.673 : m == 32 ? 0.697 : m == 64 ? 0.709 : 0.7213 / (1 + 1.079 / m);
    double estimate = alpha * m * m / sum;
    if (estimate <= 2.5 * m && empty > 0) {
        estimate = 0;                       /* only few elements: the empty drawers tell more */
        for (int left = empty + 1; left <= m; left++) {
            estimate += (double) m / left;  /* to fill one more when so many are empty takes about m / left */
        }
    }
    return (long) (estimate + 0.5);
}

/** Takes over all that another one has seen: the larger number of each pair of drawers. O(m). */
Status merge(HyperLogLog *counter, const HyperLogLog *other) {
    if (other->bits != counter->bits) {
        return STATUS_BAD_SIZE;
    }
    for (int i = 0; i < counter->count; i++) {
        if (other->drawers[i] > counter->drawers[i]) {
            counter->drawers[i] = other->drawers[i];
        }
    }
    return STATUS_OK;
}
