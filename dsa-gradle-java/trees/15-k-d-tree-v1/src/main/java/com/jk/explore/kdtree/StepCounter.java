package com.jk.explore.kdtree;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Stops looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
