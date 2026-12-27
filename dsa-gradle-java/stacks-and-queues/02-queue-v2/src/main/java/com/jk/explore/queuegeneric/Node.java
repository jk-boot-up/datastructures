package com.jk.explore.queuegeneric;

/** A node of the queue: an element of any type, and a pointer to the node behind it in the line. */
final class Node<T> {

    final T data;
    Node<T> next;            // the node behind this one, or null for the last in line

    Node(T data) {
        this.data = data;
    }
}
