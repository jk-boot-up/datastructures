package com.jk.explore.cuckoohashtablegeneric;

/**
 * Counts what a cuckoo hash table operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long looks;
    private long moves;

    void look() {
        looks++;
    }

    void move() {
        moves++;
    }

    /** Slots looked at by a search. */
    public long looks() {
        return looks;
    }

    /** Entries pushed out of a slot into their other one. */
    public long moves() {
        return moves;
    }

    public void reset() {
        looks = 0;
        moves = 0;
    }
}
