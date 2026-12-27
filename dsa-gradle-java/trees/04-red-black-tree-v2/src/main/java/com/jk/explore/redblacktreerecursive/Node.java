package com.jk.explore.redblacktreerecursive;

/** A node of the tree: a key, the two sides, and a colour. A new node is red. */
public final class Node {

    String key;
    Node left;
    Node right;
    boolean red = true;

    Node(String key) {
        this.key = key;
    }

    public String key() {
        return key;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }

    public boolean isRed() {
        return red;
    }
}
