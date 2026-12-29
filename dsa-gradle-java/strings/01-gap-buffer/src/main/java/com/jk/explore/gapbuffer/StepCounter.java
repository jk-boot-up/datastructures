package com.jk.explore.gapbuffer;

/**
 * Counts what an edit costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long moves;

    void move() {
        moves++;
    }

    /** Letters moved to another place. */
    public long moves() {
        return moves;
    }

    public void reset() {
        moves = 0;
    }
}
