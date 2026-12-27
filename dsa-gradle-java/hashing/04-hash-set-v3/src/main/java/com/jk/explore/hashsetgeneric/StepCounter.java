package com.jk.explore.hashsetgeneric;

/**
 * Counts what a set operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;

    void compare() {
        compares++;
    }

    /** Elements compared with the one sought. */
    public long compares() {
        return compares;
    }

    public void reset() {
        compares = 0;
    }
}
