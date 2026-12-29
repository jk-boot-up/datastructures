package com.jk.explore.persistentlistrecursive;

/** A node of a list. Its value never changes, and its next node is set only while a new list is being made. */
public final class Node {

    private final String value;
    private final Node next;

    Node(String value, Node next) {
        this.value = value;
        this.next = next;
    }

    public String value() {
        return value;
    }

    /** The node behind this one, or null. */
    public Node next() {
        return next;
    }
}
