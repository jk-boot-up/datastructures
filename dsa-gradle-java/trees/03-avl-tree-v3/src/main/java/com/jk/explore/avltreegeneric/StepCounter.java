package com.jk.explore.avltreegeneric;

/**
 * Counts what a tree operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long compares;
    private long turns;

    void compare() {
        compares++;
    }

    void turn() {
        turns++;
    }

    /** Keys compared with the key sought. */
    public long compares() {
        return compares;
    }

    /** Times a part of the tree was turned to make it even. */
    public long turns() {
        return turns;
    }

    public void reset() {
        compares = 0;
        turns = 0;
    }
}
