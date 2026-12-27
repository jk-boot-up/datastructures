package com.jk.explore.splaytreegeneric;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long turns;

    void turn() {
        turns++;
    }

    /** Times a part of the tree was turned. */
    public long turns() {
        return turns;
    }

    public void reset() {
        turns = 0;
    }
}
