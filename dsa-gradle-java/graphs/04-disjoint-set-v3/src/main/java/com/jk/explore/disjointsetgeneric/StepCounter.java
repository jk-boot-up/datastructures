package com.jk.explore.disjointsetgeneric;

/**
 * Counts what a disjoint-set operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long ups;

    void up() {
        ups++;
    }

    /** Steps up to the element above. */
    public long ups() {
        return ups;
    }

    public void reset() {
        ups = 0;
    }
}
