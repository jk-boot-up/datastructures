package com.jk.explore.sparsematrix;

/**
 * Counts what a question costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Entries looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
