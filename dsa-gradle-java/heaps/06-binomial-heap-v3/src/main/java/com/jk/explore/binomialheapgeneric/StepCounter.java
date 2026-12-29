package com.jk.explore.binomialheapgeneric;

/**
 * Counts what a binomial heap operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;

    void compare() {
        compares++;
    }

    /** Elements compared with each other. */
    public long compares() {
        return compares;
    }

    public void reset() {
        compares = 0;
    }
}
