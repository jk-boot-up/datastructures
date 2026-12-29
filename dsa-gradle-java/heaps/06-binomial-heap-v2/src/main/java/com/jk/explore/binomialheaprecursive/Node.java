package com.jk.explore.binomialheaprecursive;

/** A node of the heap. */
public final class Node {

    final int value;
    int size = 1;                               // the nodes in the tree below and with this one: 1, 2, 4, 8, ...
    Node below;                               // the first of the nodes below this one, the one with the largest tree
    Node next;                                // the next node below the same one, or the next tree of the heap

    Node(int value) {
        this.value = value;
    }

    public int value() {
        return value;
    }

    /** The number of nodes in the tree that begins here. */
    public int size() {
        return size;
    }

    /** The first of the nodes below this one. */
    public Node below() {
        return below;
    }

    /** The next node with the same node above. */
    public Node next() {
        return next;
    }
}
