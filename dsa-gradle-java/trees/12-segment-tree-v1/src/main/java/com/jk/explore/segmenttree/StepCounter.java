package com.jk.explore.segmenttree;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long touches;

    void touch() {
        touches++;
    }

    /** Sums used for an answer. */
    public long touches() {
        return touches;
    }

    public void reset() {
        touches = 0;
    }
}
