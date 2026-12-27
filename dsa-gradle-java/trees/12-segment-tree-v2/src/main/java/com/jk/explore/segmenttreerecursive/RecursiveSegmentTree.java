package com.jk.explore.segmenttreerecursive;

/**
 * A segment tree: the sum of every pair of neighbours, of every pair of those pairs, and so on up to one
 * sum for everything.
 *
 * <p>Any stretch of values is made of a few of these ready sums, so a question about it never reads all
 * the values. A new value changes only the sums above it, one in each row. The same tree also keeps the
 * largest value of each stretch, which running totals cannot do.
 *
 * <p>The nodes are in an array: the top is node 1, and below node i are nodes 2i and 2i + 1.
 *
 * <p>Written recursively: a node asks the two halves below it. Every call goes one row down, so the calls
 * are only as deep as the tree has rows, and cannot overflow the call stack.
 */
public final class RecursiveSegmentTree {

    private final int size;
    private final int leaves;           // the places in the lowest row: a power of two, at least size
    private final long[] sums;
    private final int[] largest;
    private final StepCounter steps = new StepCounter();

    /** Builds the tree from the values. O(n). */
    public RecursiveSegmentTree(int[] values) {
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
        build(1, values);
    }

    private void build(int node, int[] values) {
        if (node >= leaves) {                   // base case: the lowest row holds the values themselves
            int i = node - leaves;
            sums[node] = i < size ? values[i] : 0;
            largest[node] = i < size ? values[i] : Integer.MIN_VALUE;
            return;
        }
        build(2 * node, values);
        build(2 * node + 1, values);
        combine(node);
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
        set(1, 0, leaves - 1, i, value);
    }

    private void set(int node, int first, int last, int i, int value) {
        steps.enter();
        if (first == last) {
            sums[node] = value;
            largest[node] = value;
        } else {
            int middle = (first + last) / 2;
            if (i <= middle) {
                set(2 * node, first, middle, i, value);
            } else {
                set(2 * node + 1, middle + 1, last, i, value);
            }
            combine(node);
        }
        steps.exit();
    }

    /** The sum of the values from one place to another, both included. O(log n). */
    public long sum(int from, int to) {
        check(from, to);
        return sum(1, 0, leaves - 1, from, to);
    }

    /** The part of the answer that lies below a node, which covers the places from first to last. */
    private long sum(int node, int first, int last, int from, int to) {
        steps.enter();
        long sum = 0;                           // base case: nothing below this node is wanted
        if (from <= first && last <= to) {      // base case: all of it is wanted, and its sum is ready
            steps.touch();
            sum = sums[node];
        } else if (first <= to && from <= last) {
            int middle = (first + last) / 2;
            sum = sum(2 * node, first, middle, from, to) + sum(2 * node + 1, middle + 1, last, from, to);
        }
        steps.exit();
        return sum;
    }

    /** The largest of the values from one place to another, both included. O(log n). */
    public int largest(int from, int to) {
        check(from, to);
        return largest(1, 0, leaves - 1, from, to);
    }

    private int largest(int node, int first, int last, int from, int to) {
        steps.enter();
        int found = Integer.MIN_VALUE;
        if (from <= first && last <= to) {
            steps.touch();
            found = largest[node];
        } else if (first <= to && from <= last) {
            int middle = (first + last) / 2;
            found = Math.max(largest(2 * node, first, middle, from, to), largest(2 * node + 1, middle + 1, last, from, to));
        }
        steps.exit();
        return found;
    }

    private void check(int from, int to) {
        if (from < 0 || to >= size || from > to) {
            throw new IndexOutOfBoundsException("from " + from + " to " + to + " with " + size + " values");
        }
    }
}
