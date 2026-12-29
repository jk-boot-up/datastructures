package com.jk.explore.pairingheapgenericrecursive;

/** A node of the heap. */
public final class Node<E extends Comparable<E>> {

    final E value;
    Node<E> below;                               // the first of the nodes below this one
    Node<E> next;                                // the next node with the same node above

    Node(E value) {
        this.value = value;
    }

    public E value() {
        return value;
    }

    /** The first of the nodes below this one. */
    public Node<E> below() {
        return below;
    }

    /** The next node with the same node above. */
    public Node<E> next() {
        return next;
    }
}
