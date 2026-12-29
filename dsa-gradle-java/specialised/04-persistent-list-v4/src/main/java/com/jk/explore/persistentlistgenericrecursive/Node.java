package com.jk.explore.persistentlistgenericrecursive;

/** A node of a list. Its value never changes, and its next node is set only while a new list is being made. */
public final class Node<V> {

    private final V value;
    private final Node<V> next;

    Node(V value, Node<V> next) {
        this.value = value;
        this.next = next;
    }

    public V value() {
        return value;
    }

    /** The node behind this one, or null. */
    public Node<V> next() {
        return next;
    }
}
