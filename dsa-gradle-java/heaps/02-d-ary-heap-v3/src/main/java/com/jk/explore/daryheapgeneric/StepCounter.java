package com.jk.explore.daryheapgeneric;

/**
 * Counts what a d-ary heap operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long moves;
    private long compares;

    void move() {
        moves++;
    }

    void compare() {
        compares++;
    }

    /** Elements moved up or down one row. */
    public long moves() {
        return moves;
    }

    /** Elements compared with each other. */
    public long compares() {
        return compares;
    }

    public void reset() {
        moves = 0;
        compares = 0;
    }
}
