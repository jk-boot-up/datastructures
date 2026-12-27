package com.jk.explore.fenwicktree;

/**
 * A Fenwick tree, also called a binary indexed tree: running totals that are quick to correct.
 *
 * <p>Entry i holds the sum of the last few days up to day i. How many days is the largest power of two that
 * divides i: one day for every odd i, two for 2, 6 and 10, four for 4 and 12, eight for 8. A total is made
 * of a few entries that lie end to end, and a day is covered by only a few entries.
 *
 * <p>It needs one number for each day, half of what a segment tree needs or less. But it can only answer
 * questions where a part can be taken away again, as with sums. Days are counted from 1.
 */
public final class FenwickTree {

    private final long[] entries;       // entry 0 is not used
    private final StepCounter steps = new StepCounter();

    /** A tree for some days, with nothing in any of them. */
    public FenwickTree(int days) {
        if (days < 0) {
            throw new IllegalArgumentException("the number of days must not be negative");
        }
        entries = new long[days + 1];
    }

    /** The number of days. */
    public int size() {
        return entries.length - 1;
    }

    /** The sum that an entry holds, from 1 to {@link #size()}. */
    public long entry(int i) {
        check(i, 1);
        return entries[i];
    }

    public StepCounter steps() {
        return steps;
    }

    /** The largest power of two that divides i: the number of days that entry i covers. */
    public static int covers(int i) {
        return i & -i;
    }

    /** Adds to one day, which may be less than nothing. O(log n). */
    public void add(int day, long amount) {
        check(day, 1);
        for (int i = day; i < entries.length; i += covers(i)) {         // on to the next entry that covers the day
            steps.touch();
            entries[i] += amount;
        }
    }

    /** The total of all days up to this one; 0 for day 0. O(log n). */
    public long total(int day) {
        check(day, 0);
        long total = 0;
        for (int i = day; i > 0; i -= covers(i)) {                      // back to the day before this entry begins
            steps.touch();
            total += entries[i];
        }
        return total;
    }

    /** The sum from one day to another, both included. O(log n). */
    public long sum(int from, int to) {
        check(from, 1);
        check(to, from);
        return total(to) - total(from - 1);
    }

    /**
     * The first day on which the total is at least the goal, or size + 1 if it never is. O(log n).
     * No day may hold less than nothing.
     */
    public int dayOfReaching(long goal) {
        int width = 1;
        while (width <= size() / 2) {
            width *= 2;
        }
        int day = 0;                            // the goal is not yet reached on this day
        long left = goal;
        for (; width > 0; width /= 2) {
            if (day + width <= size() && entries[day + width] < left) {
                day += width;
                left -= entries[day];
            }
        }
        return goal <= 0 ? 1 : day + 1;
    }

    private void check(int day, int first) {
        if (day < first || day > size()) {
            throw new IndexOutOfBoundsException("day " + day + ", not from " + first + " to " + size());
        }
    }
}
