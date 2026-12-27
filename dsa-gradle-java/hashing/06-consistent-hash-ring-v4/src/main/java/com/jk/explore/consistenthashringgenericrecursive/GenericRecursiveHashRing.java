package com.jk.explore.consistenthashringgenericrecursive;

/**
 * A consistent hash ring: shares keys out among nodes so that adding or removing a node moves few keys.
 *
 * <p>A hash gives every key a position on a circle, from 0 to 2^32 - 1. Each node has many points on
 * the same circle. A key belongs to the first point at or after its position, going round from the
 * end to the beginning. A new node only takes the keys just before its own points, and all the others
 * stay where they were. The points are kept in a sorted array, so binary search finds the owner.
 *
 * <p>The binary search is written recursively: each call throws away half of the points.
 *
 * @param <T> the type of the nodes, and
 * @param <K> the type of the keys; for both, equal objects must have equal hash codes
 */
public final class GenericRecursiveHashRing<T, K> {

    private Point<T>[] points = newPoints(16);
    private int size;
    private final int pointsPerNode;
    private final StepCounter steps = new StepCounter();

    /** An empty ring where every node gets this many points. More points share the keys more evenly. */
    public GenericRecursiveHashRing(int pointsPerNode) {
        this.pointsPerNode = pointsPerNode;
    }

    /** The number of points on the ring. */
    public int points() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Where on the ring a hash lands, from 0 to 2^32 - 1. The mixing sends similar hashes far apart. */
    static long position(int hash) {
        int h = hash;
        h ^= h >>> 16;
        h *= 0x85ebca6b;
        h ^= h >>> 13;
        h *= 0xc2b2ae35;
        h ^= h >>> 16;
        return h & 0xffffffffL;                 // read the 32 bits as a number that is never negative
    }

    /** Puts a node's points in their sorted places. For p points on the ring each costs O(log p) to find and O(p) to shift. */
    public void add(T node) {
        int start = (int) position(node.hashCode());   // scrambled first, so alike names do not share points
        for (int i = 0; i < pointsPerNode; i++) {
            long position = position(start + i);
            int at = firstFrom(position, 0, size);
            if (size == points.length) {
                Point<T>[] bigger = newPoints(2 * size);
                for (int j = 0; j < size; j++) {
                    bigger[j] = points[j];
                }
                points = bigger;
            }
            for (int j = size; j > at; j--) {
                points[j] = points[j - 1];
            }
            points[at] = new Point<>(position, node);
            size++;
        }
    }

    /** Takes a node's points off the ring, in one pass. O(p). @return false when it had none */
    public boolean remove(T node) {
        int kept = 0;
        for (int i = 0; i < size; i++) {
            if (!points[i].node().equals(node)) {
                points[kept] = points[i];
                kept++;
            }
        }
        boolean removed = kept < size;
        for (int i = kept; i < size; i++) {
            points[i] = null;
        }
        size = kept;
        return removed;
    }

    /**
     * The node a key belongs to: the owner of the first point at or after it. O(log p) in every case.
     *
     * @throws IllegalStateException when the ring has no nodes
     */
    public T nodeFor(K key) {
        if (size == 0) {
            throw new IllegalStateException("the ring has no nodes");
        }
        int at = firstFrom(position(key.hashCode()), 0, size);
        return points[at == size ? 0 : at].node();      // past the last point, the ring starts again
    }

    /** The ring's points in order, for looking at from outside. */
    Point<T> point(int i) {
        return points[i];
    }

    /** Binary search between low and high: the index of the first point at or after a position, or size. */
    private int firstFrom(long position, int low, int high) {
        steps.enter();
        int at = low;                           // base case: nothing left between low and high
        if (low < high) {
            int mid = low + (high - low) / 2;
            steps.compare();
            at = points[mid].position() < position
                    ? firstFrom(position, mid + 1, high)
                    : firstFrom(position, low, mid);
        }
        steps.exit();
        return at;
    }

    @SuppressWarnings({"unchecked", "rawtypes"})
    private static <T> Point<T>[] newPoints(int n) {
        return (Point<T>[]) new Point[n];       // Java cannot create an array of a generic type directly
    }
}
