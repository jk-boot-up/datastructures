package com.jk.explore.intervaltreegeneric;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Intervals looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
