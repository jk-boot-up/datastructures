package com.jk.explore.consistenthashringgenericrecursive;

/**
 * Counts what a ring operation costs, so the demo prints real numbers instead of claims.
 * It also keeps the deepest recursion reached: the most call-stack frames alive at once,
 * which is the extra space a recursive operation uses.
 */
public final class StepCounter {

    private long compares;
    private int depth;
    private int maxDepth;

    void compare() {
        compares++;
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

    /** Points compared with the place sought. */
    public long compares() {
        return compares;
    }

    /** The most recursive calls that were on the call stack at once. */
    public int maxDepth() {
        return maxDepth;
    }

    public void reset() {
        compares = 0;
        depth = 0;
        maxDepth = 0;
    }
}
