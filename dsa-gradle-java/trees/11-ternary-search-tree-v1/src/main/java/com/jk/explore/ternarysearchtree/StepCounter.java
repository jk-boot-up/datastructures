package com.jk.explore.ternarysearchtree;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;

    void compare() {
        compares++;
    }

    /** Letters compared, one in each node on the way. */
    public long compares() {
        return compares;
    }

    public void reset() {
        compares = 0;
    }
}
