package com.jk.explore.radixtree;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long visits;

    void visit() {
        visits++;
    }

    /** Nodes gone into. */
    public long visits() {
        return visits;
    }

    public void reset() {
        visits = 0;
    }
}
