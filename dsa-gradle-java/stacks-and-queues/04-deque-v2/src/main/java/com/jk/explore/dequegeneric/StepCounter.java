package com.jk.explore.dequegeneric;

/**
 * Counts what a deque operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long writes;
    private long copies;

    void write() {
        writes++;
    }

    void copy() {
        copies++;
    }

    /** Elements written into the array. */
    public long writes() {
        return writes;
    }

    /** Elements copied into a bigger array. */
    public long copies() {
        return copies;
    }

    public void reset() {
        writes = 0;
        copies = 0;
    }
}
