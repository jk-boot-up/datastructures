package com.jk.explore.lrucachegeneric;

/**
 * Counts what a cache operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;

    void compare() {
        compares++;
    }

    /** Keys compared with the key sought. */
    public long compares() {
        return compares;
    }

    public void reset() {
        compares = 0;
    }
}
