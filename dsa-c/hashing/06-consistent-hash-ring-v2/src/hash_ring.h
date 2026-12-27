/**
 * A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys.
 *
 * A hash gives every key a position on a circle, from 0 to 2^32 - 1. Each node has many points on the
 * same circle. A key belongs to the first point at or after its position, going round from the end to the
 * beginning. A new node only takes the keys just before its own points, and all the others stay where
 * they were. The points are kept in a sorted array, so binary search finds the owner.
 *
 * The binary search is written recursively: each call throws away half of the points.
 *
 * The ring stores the addresses of the nodes, which the caller keeps. It does not store the keys.
 */
#ifndef HASH_RING_H
#define HASH_RING_H

#include <stdint.h>

typedef enum {
    STATUS_OK,
    STATUS_NO_NODES,
    STATUS_NOT_FOUND,
    STATUS_NO_MEMORY
} Status;

/** A place on the ring that belongs to a node: every key between the point before and this one is the node's. */
typedef struct {
    uint32_t position;
    const char *node;
} Point;

typedef struct {
    Point *points;              /* sorted by position */
    int size;
    int capacity;
    int points_per_node;
} HashRing;

uint32_t hash_string(const char *s);
uint32_t position_of(uint32_t hash);
Status   create(HashRing *ring, int points_per_node);
void     destroy(HashRing *ring);
Status   add_node(HashRing *ring, const char *node);
Status   remove_node(HashRing *ring, const char *node);
Status   node_for(const HashRing *ring, const char *key, const char **node);

#endif
