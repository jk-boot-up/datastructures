package com.jk.explore.disjointsetgenericrecursive;

/**
 * Counts what a disjoint-set operation costs, so the demo prints real numbers instead of claims.
 * It also keeps the deepest recursion reached: the most call-stack frames alive at once,
 * which is the extra space a recursive operation uses.
 */
public final class StepCounter {

    private long ups;
    private int depth;
    private int maxDepth;

    void up() {
        ups++;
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

    /** Steps up to the element above. */
    public long ups() {
        return ups;
    }

    /** The most recursive calls that were on the call stack at once. */
    public int maxDepth() {
        return maxDepth;
    }

    public void reset() {
        ups = 0;
        depth = 0;
        maxDepth = 0;
    }
}
