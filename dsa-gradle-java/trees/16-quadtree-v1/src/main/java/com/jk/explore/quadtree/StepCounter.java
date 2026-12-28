package com.jk.explore.quadtree;

/**
 * Counts what an operation on the map costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long opens;

    void open() {
        opens++;
    }

    /** Squares opened. */
    public long opens() {
        return opens;
    }

    public void reset() {
        opens = 0;
    }
}
