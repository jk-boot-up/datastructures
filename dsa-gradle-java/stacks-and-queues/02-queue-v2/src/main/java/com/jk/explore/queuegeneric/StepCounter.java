package com.jk.explore.queuegeneric;

/**
 * Counts what a queue operation costs, so the demo prints real numbers instead of claims.
 */
public final class StepCounter {

    private long steps;

    void step() {
        steps++;
    }

    /** Nodes visited: one per enqueue, dequeue or look at an end; one per node for a search or a display. */
    public long steps() {
        return steps;
    }

    public void reset() {
        steps = 0;
    }
}
