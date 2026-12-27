package com.jk.explore.treaprecursive;

/** A node of the treap: a key, the number it drew, and the two sides. */
public final class Node {

    final int key;
    final int draw;
    Node left;
    Node right;

    Node(int key, int draw) {
        this.key = key;
        this.draw = draw;
    }

    public int key() {
        return key;
    }

    /** The number drawn: no node below this one has a higher one. */
    public int draw() {
        return draw;
    }

    public Node left() {
        return left;
    }

    public Node right() {
        return right;
    }
}
