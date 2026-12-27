package com.jk.explore.circularbuffergeneric;

/**
 * Counts what a circular-buffer operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long steps;

    void step() {
        steps++;
    }

    /** Array places touched. */
    public long steps() {
        return steps;
    }

    public void reset() {
        steps = 0;
    }
}
