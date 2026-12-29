package com.jk.explore.binaryheapgenericrecursive;

/**
 * Counts what a binary heap operation costs, so the demo prints real numbers instead of claims.
 * It also keeps the deepest recursion reached: the most call-stack frames alive at once,
 * which is the extra space a recursive operation uses.
 */
public final class StepCounter {

    private long moves;
    private int depth;
    private int maxDepth;

    void move() {
        moves++;
    }

    /** A recursive call begins: one more frame on the call stack. */
    void enter() {
        depth++;
        if (depth > maxDepth) {
            maxDepth = depth;
        }
    }

    /** A recursive call returns: its frame is gone. */
    void exit() {
        depth--;
    }

    /** Elements moved up or down one row. */
    public long moves() {
        return moves;
    }

    /** The most recursive calls that were on the call stack at once. */
    public int maxDepth() {
        return maxDepth;
    }

    public void reset() {
        moves = 0;
        depth = 0;
        maxDepth = 0;
    }
}
