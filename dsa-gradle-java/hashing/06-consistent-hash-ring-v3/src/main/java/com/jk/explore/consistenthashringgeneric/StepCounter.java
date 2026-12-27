package com.jk.explore.consistenthashringgeneric;

/**
 * Counts what a ring operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;

    void compare() {
        compares++;
    }

    /** Points compared with the place sought. */
    public long compares() {
        return compares;
    }

    public void reset() {
        compares = 0;
    }
}
