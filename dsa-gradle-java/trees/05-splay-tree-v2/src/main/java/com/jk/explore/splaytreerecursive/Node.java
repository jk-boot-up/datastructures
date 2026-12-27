package com.jk.explore.splaytreerecursive;

/** A node of the tree: a key and the two sides. Nothing else is stored to keep the tree in shape. */
public final class Node {

    final String key;
    Node left;
    Node right;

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
}
