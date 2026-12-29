package com.jk.explore.fibonacciheapgeneric;

/**
 * Counts what a Fibonacci heap operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long links;
    private long cuts;

    void link() {
        links++;
    }

    void cut() {
        cuts++;
    }

    /** Trees hung below another tree. */
    public long links() {
        return links;
    }

    /** Nodes taken off and made a tree of their own. */
    public long cuts() {
        return cuts;
    }

    public void reset() {
        links = 0;
        cuts = 0;
    }
}
