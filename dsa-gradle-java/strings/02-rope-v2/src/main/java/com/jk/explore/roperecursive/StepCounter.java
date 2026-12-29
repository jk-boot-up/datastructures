package com.jk.explore.roperecursive;

/**
 * Counts what an edit costs, so the demo prints real numbers instead of claims.
 * It also keeps the deepest recursion reached: the most call-stack frames alive at once,
 * which is the extra space a recursive operation uses.
 */
public final class StepCounter {

    private long steps;
    private int depth;
    private int maxDepth;

    void step() {
        steps++;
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

    /** Steps down from one node to the next. */
    public long steps() {
        return steps;
    }

    /** The most recursive calls that were on the call stack at once. */
    public int maxDepth() {
        return maxDepth;
    }

    public void reset() {
        steps = 0;
        depth = 0;
        maxDepth = 0;
    }
}
