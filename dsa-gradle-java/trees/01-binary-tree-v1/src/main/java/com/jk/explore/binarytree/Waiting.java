package com.jk.explore.binarytree;

/** The nodes a walk has passed and must come back to, newest first: a stack made of linked cells. */
final class Waiting {

    private Cell top;
    private int size;

    private static final class Cell {
        final Node node;
        final Cell below;

        Cell(Node node, Cell below) {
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

    void push(Node node) {
        top = new Cell(node, top);
        size++;
    }

    Node peek() {
        return top.node;
    }

    Node pop() {
        Node node = top.node;
        top = top.below;
        size--;
        return node;
    }
}
