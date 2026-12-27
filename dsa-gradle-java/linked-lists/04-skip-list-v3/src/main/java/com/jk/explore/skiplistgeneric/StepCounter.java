package com.jk.explore.skiplistgeneric;

/**
 * Counts what a skip list operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long steps;
    private long pointerChanges;

    void step() {
        steps++;
    }

    void pointer(int n) {
        pointerChanges += n;
    }

    /** Nodes stepped on: one for each move forward, and one for the last look on the bottom level. */
    public long steps() {
        return steps;
    }

    /** Forward pointers set or changed. */
    public long pointerChanges() {
        return pointerChanges;
    }

    public void reset() {
        steps = 0;
        pointerChanges = 0;
    }
}
