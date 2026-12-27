package com.jk.explore.stackgeneric;

/**
 * Counts what a stack operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long steps;

    void step() {
        steps++;
    }

    /** Array places touched: one per push, pop or peek; one per element for a display or a search. */
    public long steps() {
        return steps;
    }

    public void reset() {
        steps = 0;
    }
}
