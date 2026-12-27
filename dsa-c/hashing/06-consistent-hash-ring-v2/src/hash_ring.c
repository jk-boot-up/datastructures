/** The ring's operations: a sorted array of points, and a recursive binary search. */
#include "hash_ring.h"

#include <stdlib.h>
#include <string.h>

/** Start at 0, then for each letter multiply by 31 and add the letter's code. Extra bits are dropped. */
uint32_t hash_string(const char *s) {
    uint32_t h = 0;
    for (const char *c = s; *c != '\0'; c++) {
        h = 31 * h + (unsigned char) *c;
    }
    return h;
}

/** Where on the ring a hash lands, from 0 to 2^32 - 1. The mixing sends similar hashes far apart. */
uint32_t position_of(uint32_t h) {
    h ^= h >> 16;
    h *= 0x85ebca6bu;
    h ^= h >> 13;
    h *= 0xc2b2ae35u;
    h ^= h >> 16;
    return h;
}

Status create(HashRing *ring, int points_per_node) {
    ring->points = malloc(16 * sizeof *ring->points);
    ring->size = 0;
    ring->capacity = 16;
    ring->points_per_node = points_per_node;
    return ring->points == NULL ? STATUS_NO_MEMORY : STATUS_OK;
}

void destroy(HashRing *ring) {
    free(ring->points);
    ring->points = NULL;
    ring->size = ring->capacity = 0;
}

/** Binary search between low and high: the index of the first point at or after a position, or high. */
static int first_from(const HashRing *ring, uint32_t position, int low, int high) {
    if (low == high) {                      /* base case: nothing left between them */
        return low;
    }
    int mid = low + (high - low) / 2;
    if (ring->points[mid].position < position) {
        return first_from(ring, position, mid + 1, high);
    }
    return first_from(ring, position, low, mid);
}

/** Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. */
Status add_node(HashRing *ring, const char *node) {
    int needed = ring->size + ring->points_per_node;
    if (needed > ring->capacity) {          /* all the room first, so a failure leaves the ring as it was */
        int capacity = needed > 2 * ring->capacity ? needed : 2 * ring->capacity;
        Point *bigger = realloc(ring->points, (size_t) capacity * sizeof *bigger);
        if (bigger == NULL) {
            return STATUS_NO_MEMORY;
        }
        ring->points = bigger;
        ring->capacity = capacity;
    }
    uint32_t start = position_of(hash_string(node));     /* scrambled first, so alike names do not share points */
    for (int i = 0; i < ring->points_per_node; i++) {
        uint32_t position = position_of(start + (uint32_t) i);
        int at = first_from(ring, position, 0, ring->size);
        for (int j = ring->size; j > at; j--) {
            ring->points[j] = ring->points[j - 1];
        }
        ring->points[at] = (Point) {position, node};
        ring->size++;
    }
    return STATUS_OK;
}

/** Takes a node's points off the ring, in one pass. O(p). */
Status remove_node(HashRing *ring, const char *node) {
    int kept = 0;
    for (int i = 0; i < ring->size; i++) {
        if (strcmp(ring->points[i].node, node) != 0) {
            ring->points[kept++] = ring->points[i];
        }
    }
    Status status = kept < ring->size ? STATUS_OK : STATUS_NOT_FOUND;
    ring->size = kept;
    return status;
}

/** The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. */
Status node_for(const HashRing *ring, const char *key, const char **node) {
    if (ring->size == 0) {
        return STATUS_NO_NODES;
    }
    int at = first_from(ring, position_of(hash_string(key)), 0, ring->size);
    *node = ring->points[at == ring->size ? 0 : at].node;       /* past the last point, the ring starts again */
    return STATUS_OK;
}
