package com.jk.explore.circularlinkedlistgenericrecursive;

/**
 * A node of a circular linked list: the data it holds and a pointer to the next node. In a
 * circular list no node's {@code next} is {@code null}: the last node's next is the first node.
 */
public final class Node<T> {

    /** The data this node holds: a reference to an object of type T. */
    final T data;

    /** Pointer to the next node; for the last node, the first node. */
    Node<T> next;

    Node(T data) {
        this.data = data;
    }

    public T data() {
        return data;
    }

    public Node<T> next() {
        return next;
    }
}
