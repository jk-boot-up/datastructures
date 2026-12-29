package com.jk.explore.rope;

/**
 * Counts what an edit costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long steps;

    void step() {
        steps++;
    }

    /** Steps down from one node to the next. */
    public long steps() {
        return steps;
    }

    public void reset() {
        steps = 0;
    }
}
