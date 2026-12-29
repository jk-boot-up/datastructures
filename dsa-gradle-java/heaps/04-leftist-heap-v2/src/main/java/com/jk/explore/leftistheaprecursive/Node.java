package com.jk.explore.leftistheaprecursive;

/** A node of the heap. */
public final class Node {

    final int value;
    int way = 1;                                // the nodes from here to an empty place, always going right
    Node left;
    Node right;

    Node(int value) {
        this.value = value;
    }

    public int value() {
        return value;
    }

    /** The number of nodes on the way that starts here and always goes right. */
    public int way() {
        return way;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }
}
