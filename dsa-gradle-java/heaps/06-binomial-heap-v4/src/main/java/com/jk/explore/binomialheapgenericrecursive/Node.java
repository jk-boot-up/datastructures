package com.jk.explore.binomialheapgenericrecursive;

/** A node of the heap. */
public final class Node<E extends Comparable<E>> {

    final E value;
    int size = 1;                               // the nodes in the tree below and with this one: 1, 2, 4, 8, ...
    Node<E> below;                               // the first of the nodes below this one, the one with the largest tree
    Node<E> next;                                // the next node below the same one, or the next tree of the heap

    Node(E value) {
        this.value = value;
    }

    public E value() {
        return value;
    }

    /** The number of nodes in the tree that begins here. */
    public int size() {
        return size;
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
