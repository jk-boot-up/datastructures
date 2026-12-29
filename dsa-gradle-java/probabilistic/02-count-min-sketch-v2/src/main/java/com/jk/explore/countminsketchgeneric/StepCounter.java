package com.jk.explore.countminsketchgeneric;

/**
 * Counts what a count costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Counters looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
