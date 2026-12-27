package com.jk.explore.btreegeneric;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long opens;
    private long compares;

    void open() {
        opens++;
    }

    void compare() {
        compares++;
    }

    /** Drawers opened, that is, nodes looked into. */
    public long opens() {
        return opens;
    }

    /** Keys compared with the key sought. */
    public long compares() {
        return compares;
    }

    public void reset() {
        opens = 0;
        compares = 0;
    }
}
