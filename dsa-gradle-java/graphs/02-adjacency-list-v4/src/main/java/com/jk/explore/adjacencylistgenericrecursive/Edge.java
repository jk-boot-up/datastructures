package com.jk.explore.adjacencylistgenericrecursive;

/** An edge in the list of the vertex where it begins. */
public final class Edge {

    final int to;
    Edge next;

    Edge(int to) {
        this.to = to;
    }

    /** The number of the vertex where the edge ends. */
    public int to() {
        return to;
    }

    public Edge next() {
        return next;
    }
}
