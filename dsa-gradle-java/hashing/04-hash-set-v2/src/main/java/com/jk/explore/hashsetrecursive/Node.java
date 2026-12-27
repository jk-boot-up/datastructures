package com.jk.explore.hashsetrecursive;

/** One element, and the next element in the same bucket. */
final class Node {

    final String element;
    Node next;

    Node(String element, Node next) {
        this.element = element;
        this.next = next;
    }
}
