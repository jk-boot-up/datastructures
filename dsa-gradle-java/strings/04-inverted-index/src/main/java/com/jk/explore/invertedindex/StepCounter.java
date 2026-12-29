package com.jk.explore.invertedindex;

/**
 * Counts what a question costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;
    private long steps;

    void look() {
        looks++;
    }

    void step() {
        steps++;
    }

    /** Words of the index looked at. */
    public long looks() {
        return looks;
    }

    /** Steps through the lists of pages. */
    public long steps() {
        return steps;
    }

    public void reset() {
        looks = 0;
        steps = 0;
    }
}
