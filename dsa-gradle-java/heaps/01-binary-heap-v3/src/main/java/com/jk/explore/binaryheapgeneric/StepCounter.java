package com.jk.explore.binaryheapgeneric;

/**
 * Counts what a binary heap operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long moves;

    void move() {
        moves++;
    }

    /** Elements moved up or down one row. */
    public long moves() {
        return moves;
    }

    public void reset() {
        moves = 0;
    }
}
