package com.jk.explore.intervaltree;

/** A node of the tree: an interval, the latest end in its part of the tree, and the two sides. */
public final class Node {

    int start;
    int end;
    int latest;
    Node left;
    Node right;
    Node above;

    Node(int start, int end) {
        this.start = start;
        this.end = end;
        this.latest = end;
    }

    public int start() {
        return start;
    }

    public int end() {
        return end;
    }

    /** The latest end of this interval and of all those below it. */
    public int latest() {
        return latest;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }
}
