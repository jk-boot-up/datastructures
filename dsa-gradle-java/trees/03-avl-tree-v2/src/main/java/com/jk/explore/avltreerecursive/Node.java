package com.jk.explore.avltreerecursive;

/** A node of the tree: a key, the two sides, and how many rows there are from here down. */
public final class Node {

    int key;
    Node left;
    Node right;
    int height = 1;

    Node(int key) {
        this.key = key;
    }

    public int key() {
        return key;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }

    public int height() {
        return height;
    }
}
