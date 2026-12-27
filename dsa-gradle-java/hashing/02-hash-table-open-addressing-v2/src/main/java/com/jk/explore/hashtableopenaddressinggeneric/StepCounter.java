package com.jk.explore.hashtableopenaddressinggeneric;

/**
 * Counts what a hash table operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long probes;
    private long moves;

    void probe() {
        probes++;
    }

    void move() {
        moves++;
    }

    /** Slots looked at. */
    public long probes() {
        return probes;
    }

    /** Entries put in place again when the table is rebuilt. */
    public long moves() {
        return moves;
    }

    public void reset() {
        probes = 0;
        moves = 0;
    }
}
