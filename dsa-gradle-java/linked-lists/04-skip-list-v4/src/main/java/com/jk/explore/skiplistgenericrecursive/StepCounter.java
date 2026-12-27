package com.jk.explore.skiplistgenericrecursive;

/**
 * Counts what a skip list operation costs, so the demo prints real numbers instead of claims.
 * It also keeps the deepest recursion reached: the most call-stack frames alive at once,
 * which is the extra space a recursive operation uses.
 */
public final class StepCounter {

    private long steps;
    private long pointerChanges;
    private int depth;
    private int maxDepth;

    void step() {
        steps++;
    }

    void pointer(int n) {
        pointerChanges += n;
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

    /** Nodes stepped on: one for each move forward, and one for the last look on the bottom level. */
    public long steps() {
        return steps;
    }

    /** Forward pointers set or changed. */
    public long pointerChanges() {
        return pointerChanges;
    }

    /** The most recursive calls that were on the call stack at once. */
    public int maxDepth() {
        return maxDepth;
    }

    public void reset() {
        steps = 0;
        pointerChanges = 0;
        depth = 0;
        maxDepth = 0;
    }
}
