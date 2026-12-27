package com.jk.explore.binarytreerecursive;

/** A node of a binary tree: an element, and at most two nodes below it. */
public final class Node {

    final String data;
    Node left;
    Node right;

    Node(String data) {
        this.data = data;
    }

    public String data() {
        return data;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }
}
