package com.jk.explore.leftistheapgenericrecursive;

/** A node of the heap. */
public final class Node<E extends Comparable<E>> {

    final E value;
    int way = 1;                                // the nodes from here to an empty place, always going right
    Node<E> left;
    Node<E> right;

    Node(E value) {
        this.value = value;
    }

    public E value() {
        return value;
    }

    /** The number of nodes on the way that starts here and always goes right. */
    public int way() {
        return way;
    }

    public Node<E> left() {
        return left;
    }

    public Node<E> right() {
        return right;
    }
}
