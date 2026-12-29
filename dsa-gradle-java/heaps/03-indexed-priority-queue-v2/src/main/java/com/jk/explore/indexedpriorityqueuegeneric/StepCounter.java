package com.jk.explore.indexedpriorityqueuegeneric;

/**
 * Counts what a priority queue operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long moves;

    void move() {
        moves++;
    }

    /** Items moved up or down one row. */
    public long moves() {
        return moves;
    }

    public void reset() {
        moves = 0;
    }
}
