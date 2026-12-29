package com.jk.explore.countminsketchgeneric;

/**
 * A small table of counters that tells about how often each element has come, without storing the elements.
 *
 * <p>Each row has one counter for every element, but many elements share it. So a counter may be too large, because of
 * the others, but it is never too small. The smallest of an element's counters is the best guess.
 *
 * @param <V> the type of the elements, which need a good hashCode
 */
public final class GenericCountMinSketch<V> {

    private final long[] counters;          // one row after another
    private final int rows;
    private final int columns;
    private final StepCounter steps = new StepCounter();

    public GenericCountMinSketch(int rows, int columns) {
        if (rows < 1 || columns < 1) {
            throw new IllegalArgumentException("a table needs rows and columns");
        }
        this.rows = rows;
        this.columns = columns;
        counters = new long[rows * columns];
    }

    public int rows() {
        return rows;
    }

    public int columns() {
        return columns;
    }

    public StepCounter steps() {
        return steps;
    }

    public long counter(int row, int column) {
        return counters[row * columns + column];
    }

    /** Counts an element once more. O(d) for d rows. @return how often it has come now, or a little more */
    public long add(V element) {
        int hash = element.hashCode();
        long least = Long.MAX_VALUE;
        for (int row = 0; row < rows; row++) {
            steps.look();
            least = Math.min(least, ++counters[row * columns + column(hash, row)]);
        }
        return least;
    }

    /** How often an element has come, or a little more, but never less. O(d) for d rows. */
    public long count(V element) {
        int hash = element.hashCode();
        long least = Long.MAX_VALUE;
        for (int row = 0; row < rows; row++) {
            steps.look();
            least = Math.min(least, counters[row * columns + column(hash, row)]);
        }
        return least;
    }

    /** Adds the counters of another table of the same size, as if this one had seen its elements too. O(w d). */
    public void merge(GenericCountMinSketch<V> other) {
        if (other.rows != rows || other.columns != columns) {
            throw new IllegalArgumentException("the tables need the same size");
        }
        for (int i = 0; i < counters.length; i++) {
            counters[i] += other.counters[i];
        }
    }

    /** The column of an element in a row. */
    public int column(V element, int row) {
        return column(element.hashCode(), row);
    }

    /** Mixes all bits of the hash well, and in another way for each row, so that each row looks like chance. */
    private int column(int hash, int row) {
        int h = hash + row * 0x9e3779b9;
        h = (h ^ h >>> 16) * 0x7feb352d;
        h = (h ^ h >>> 15) * 0x846ca68b;
        return Integer.remainderUnsigned(h ^ h >>> 16, columns);
    }
}
