package com.jk.explore.adjacencylistgeneric;

/**
 * Counts what a graph operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Edges looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
