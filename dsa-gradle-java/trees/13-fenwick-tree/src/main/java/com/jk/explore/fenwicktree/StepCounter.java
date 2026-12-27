package com.jk.explore.fenwicktree;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long touches;

    void touch() {
        touches++;
    }

    /** Entries read or changed. */
    public long touches() {
        return touches;
    }

    public void reset() {
        touches = 0;
    }
}
