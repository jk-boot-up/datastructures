package com.jk.explore.queue;

/** A node of the queue: one element, and a pointer to the node behind it in the line. */
final class Node {

    final String data;
    Node next;            // the node behind this one, or null for the last in line

    Node(String data) {
        this.data = data;
    }
}
