package com.jk.explore.fibonacciheapgeneric;

/** A node of the heap. The heap hands it out when an element comes in, so that its value can be made smaller later. */
public final class Node<E extends Comparable<E>> {

    E value;
    Node<E> above;
    Node<E> below;                               // one of the nodes below this one
    Node<E> left = this;                         // the neighbours: all nodes below the same one stand in a ring
    Node<E> right = this;
    int children;                           // how many nodes stand right below this one
    boolean lostOne;                        // one of them has been taken away already

    Node(E value) {
        this.value = value;
    }

    public E value() {
        return value;
    }

    public Node<E> above() {
        return above;
    }

    public Node<E> below() {
        return below;
    }

    public Node<E> left() {
        return left;
    }

    public Node<E> right() {
        return right;
    }

    public int children() {
        return children;
    }

    public boolean lostOne() {
        return lostOne;
    }
}
