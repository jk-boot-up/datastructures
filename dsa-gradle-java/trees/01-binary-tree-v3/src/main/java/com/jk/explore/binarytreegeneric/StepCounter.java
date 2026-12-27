package com.jk.explore.binarytreegeneric;

/**
 * Counts what a walk costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long visits;

    void visit() {
        visits++;
    }

    /** Nodes visited. */
    public long visits() {
        return visits;
    }

    public void reset() {
        visits = 0;
    }
}
