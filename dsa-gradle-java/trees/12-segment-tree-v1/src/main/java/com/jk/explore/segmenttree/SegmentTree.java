package com.jk.explore.segmenttree;

/**
 * A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one
 * sum for everything.
 *
 * <p>Any stretch of values is made of a few of these ready sums, so a question about it never reads all
 * the values. A new value changes only the sums above it, one in each row. The same tree also keeps the
 * largest value of each stretch, which running totals cannot do.
 *
 * <p>The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.
 */
public final class SegmentTree {

    private final int size;
    private final int leaves;           // the places in the lowest row: a power of two, at least size
    private final long[] sums;
    private final int[] largest;
    private final StepCounter steps = new StepCounter();

    /** Builds the tree from the values. O(n). */
    public SegmentTree(int[] values) {
        if (values.length == 0) {
            throw new IllegalArgumentException("a segment tree needs at least one value");
        }
        size = values.length;
        int places = 1;
        while (places < size) {
            places *= 2;
        }
        leaves = places;
        sums = new long[2 * leaves];
        largest = new int[2 * leaves];
        for (int i = 0; i < leaves; i++) {      // the lowest row holds the values themselves
            sums[leaves + i] = i < size ? values[i] : 0;
            largest[leaves + i] = i < size ? values[i] : Integer.MIN_VALUE;
        }
        for (int node = leaves - 1; node >= 1; node--) {
            combine(node);
        }
    }

    /** Works a node out from the two below it. */
    private void combine(int node) {
        sums[node] = sums[2 * node] + sums[2 * node + 1];
        largest[node] = Math.max(largest[2 * node], largest[2 * node + 1]);
    }

    /** The number of values. */
    public int size() {
        return size;
    }

    /** The number of places in the lowest row. */
    public int leaves() {
        return leaves;
    }

    /** The sum kept in a node: 1 is the top, and the lowest row starts at {@link #leaves()}. */
    public long sumAt(int node) {
        return sums[node];
    }

    public StepCounter steps() {
        return steps;
    }

    /** Puts a new value in place i, and corrects one sum in each row above. O(log n). */
    public void set(int i, int value) {
        check(i, i);
        int node = leaves + i;
        sums[node] = value;
        largest[node] = value;
        for (node /= 2; node >= 1; node /= 2) {
            combine(node);
        }
    }

    /** The sum of the values from one place to another, both included. O(log n). */
    public long sum(int from, int to) {
        check(from, to);
        long sum = 0;
        int left = leaves + from;
        int right = leaves + to;
        while (left <= right) {
            if (left % 2 == 1) {                // the node above also covers a value before the first
                steps.touch();
                sum += sums[left++];
            }
            if (right % 2 == 0) {               // the node above also covers a value after the last
                steps.touch();
                sum += sums[right--];
            }
            left /= 2;
            right /= 2;
        }
        return sum;
    }

    /** The largest of the values from one place to another, both included. O(log n). */
    public int largest(int from, int to) {
        check(from, to);
        int found = Integer.MIN_VALUE;
        int left = leaves + from;
        int right = leaves + to;
        while (left <= right) {
            if (left % 2 == 1) {
                steps.touch();
                found = Math.max(found, largest[left++]);
            }
            if (right % 2 == 0) {
                steps.touch();
                found = Math.max(found, largest[right--]);
            }
            left /= 2;
            right /= 2;
        }
        return found;
    }

    private void check(int from, int to) {
        if (from < 0 || to >= size || from > to) {
            throw new IndexOutOfBoundsException("from " + from + " to " + to + " with " + size + " values");
        }
    }
}
