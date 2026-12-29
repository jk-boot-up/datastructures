package com.jk.explore.persistentlistgeneric;

/**
 * Counts what a change costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long copies;

    void copy() {
        copies++;
    }

    /** Nodes made. */
    public long copies() {
        return copies;
    }

    public void reset() {
        copies = 0;
    }
}
