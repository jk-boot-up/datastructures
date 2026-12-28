package com.jk.explore.kdtreerecursive;

/** A node of the tree: a stop, and the line through it that divides the map in two. */
public final class Node {

    final Stop stop;
    final boolean byX;
    Node left;
    Node right;

    Node(Stop stop, boolean byX) {
        this.stop = stop;
        this.byX = byX;
    }

    public Stop stop() {
        return stop;
    }

    /** True when the line runs from north to south, so that x decides the side; otherwise y does. */
    public boolean byX() {
        return byX;
    }

    /** The stops with a smaller x, or a smaller y. */
    public Node left() {
        return left;
    }

    /** The stops with a larger x, or a larger y. */
    public Node right() {
        return right;
    }
}
