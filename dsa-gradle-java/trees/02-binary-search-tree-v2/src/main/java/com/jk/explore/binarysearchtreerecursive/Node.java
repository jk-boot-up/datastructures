package com.jk.explore.binarysearchtreerecursive;

/** A node of the tree: a key, with every smaller key on its left and every larger key on its right. */
public final class Node {

    int key;
    Node left;
    Node right;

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
}
