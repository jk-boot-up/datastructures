package com.jk.explore.binarytreegeneric;

/** The nodes a walk has passed and must come back to, newest first: a stack made of linked cells. */
final class Waiting<T> {

    private Cell<T> top;
    private int size;

    private static final class Cell<T> {
        final Node<T> node;
        final Cell<T> below;

        Cell(Node<T> node, Cell<T> below) {
            this.node = node;
            this.below = below;
        }
    }

    boolean isEmpty() {
        return top == null;
    }

    int size() {
        return size;
    }

    void push(Node<T> node) {
        top = new Cell<>(node, top);
        size++;
    }

    Node<T> peek() {
        return top.node;
    }

    Node<T> pop() {
        Node<T> node = top.node;
        top = top.below;
        size--;
        return node;
    }
}
