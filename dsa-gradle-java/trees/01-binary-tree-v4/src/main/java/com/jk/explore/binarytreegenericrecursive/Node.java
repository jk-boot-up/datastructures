package com.jk.explore.binarytreegenericrecursive;

/** A node of a binary tree: an element, and at most two nodes below it. */
public final class Node<T> {

    final T data;
    Node<T> left;
    Node<T> right;

    Node(T data) {
        this.data = data;
    }

    public T data() {
        return data;
    }

    public Node<T> left() {
        return left;
    }

    public Node<T> right() {
        return right;
    }
}
