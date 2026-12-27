package com.jk.explore.hashtableseparatechaininggeneric;

/**
 * Counts what a hash table operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;
    private long moves;

    void compare() {
        compares++;
    }

    void move() {
        moves++;
    }

    /** Keys compared with the key sought: one for each node looked at in a chain. */
    public long compares() {
        return compares;
    }

    /** Nodes moved to another place when the table grows. */
    public long moves() {
        return moves;
    }

    public void reset() {
        compares = 0;
        moves = 0;
    }
}
