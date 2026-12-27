package com.jk.explore.trie;

/**
 * Counts what a trie operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;

    void look() {
        looks++;
    }

    /** Letters looked at, one for each step down. */
    public long looks() {
        return looks;
    }

    public void reset() {
        looks = 0;
    }
}
