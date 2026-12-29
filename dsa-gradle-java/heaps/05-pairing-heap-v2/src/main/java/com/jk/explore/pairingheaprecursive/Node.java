package com.jk.explore.pairingheaprecursive;

/** A node of the heap. */
public final class Node {

    final int value;
    Node below;                               // the first of the nodes below this one
    Node next;                                // the next node with the same node above

    Node(int value) {
        this.value = value;
    }

    public int value() {
        return value;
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
