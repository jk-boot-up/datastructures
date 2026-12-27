package com.jk.explore.bplustreegeneric;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long opens;

    void open() {
        opens++;
    }

    /** Pages opened, that is, nodes looked into. */
    public long opens() {
        return opens;
    }

    public void reset() {
        opens = 0;
    }
}
