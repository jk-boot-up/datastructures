package com.jk.explore.suffixarray;

/**
 * Counts what a search costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Endings of the text looked at. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
