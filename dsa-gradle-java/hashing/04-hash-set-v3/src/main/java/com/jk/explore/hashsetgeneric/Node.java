package com.jk.explore.hashsetgeneric;

/** One element, and the next element in the same bucket. */
final class Node<T> {

    final T element;
    Node<T> next;

    Node(T element, Node<T> next) {
        this.element = element;
        this.next = next;
    }
}
