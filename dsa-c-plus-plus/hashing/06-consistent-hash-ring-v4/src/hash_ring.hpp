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
 * Nodes need ==, and nodes and keys need a function hash_of; equal ones must have equal hashes.
 */
#ifndef HASH_RING_HPP
#define HASH_RING_HPP

#include <stdexcept>

#include "hash.hpp"

template <typename T, typename K>
class HashRing {
public:
    /** A place on the ring that belongs to a node: every key between the point before and this one is the node's. */
    struct Point {
        unsigned position = 0;
        T node{};
    };

    /** An empty ring where every node gets this many points. More points share the keys more evenly. */
    explicit HashRing(int each) : points_per_node(each), points(new Point[16]) {
    }

    ~HashRing() {
        delete[] points;
    }

    HashRing(const HashRing &) = delete;
    HashRing &operator=(const HashRing &) = delete;

    /** The number of points on the ring. */
    int size() const {
        return count;
    }

    const Point &point(int i) const {
        return points[i];
    }

    /** Puts a node's points in their sorted places. For p points each costs O(log p) to find and O(p) to shift. */
    void add(const T &node) {
        unsigned start = position_of(hash_of(node));    /* scrambled first, so alike names do not share points */
        for (int i = 0; i < points_per_node; i++) {
            unsigned position = position_of(start + static_cast<unsigned>(i));
            int at = first_from(position, 0, count);
            if (count == capacity) {
                grow();
            }
            for (int j = count; j > at; j--) {
                points[j] = points[j - 1];
            }
            points[at] = Point{position, node};
            count++;
        }
    }

    /** Takes a node's points off the ring, in one pass. False when it had none. O(p). */
    bool remove(const T &node) {
        int kept = 0;
        for (int i = 0; i < count; i++) {
            if (!(points[i].node == node)) {
                points[kept++] = points[i];
            }
        }
        bool removed = kept < count;
        count = kept;
        return removed;
    }

    /** The node a key belongs to: the owner of the first point at or after it. O(log p) in every case. */
    const T &node_for(const K &key) const {
        if (count == 0) {
            throw std::logic_error("the ring has no nodes");
        }
        int at = first_from(position_of(hash_of(key)), 0, count);
        return points[at == count ? 0 : at].node;       /* past the last point, the ring starts again */
    }

private:
    /** Binary search between low and high: the index of the first point at or after a position, or count. */
    int first_from(unsigned position, int low, int high) const {
        if (low == high) {                              /* base case: nothing left between them */
            return low;
        }
        int mid = low + (high - low) / 2;
        return points[mid].position < position ? first_from(position, mid + 1, high) : first_from(position, low, mid);
    }

    void grow() {
        Point *bigger = new Point[2 * capacity];
        for (int i = 0; i < count; i++) {
            bigger[i] = points[i];
        }
        delete[] points;
        points = bigger;
        capacity *= 2;
    }

    int points_per_node;
    Point *points;
    int capacity = 16;
    int count = 0;
};

#endif
