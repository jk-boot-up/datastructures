package com.jk.explore.adjacencymatrixgeneric;

/**
 * Counts what a graph operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Cells of the table looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
