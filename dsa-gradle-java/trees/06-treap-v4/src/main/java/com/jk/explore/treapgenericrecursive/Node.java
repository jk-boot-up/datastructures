package com.jk.explore.treapgenericrecursive;

/** A node of the treap: a key, the number it drew, and the two sides. */
public final class Node<K extends Comparable<K>> {

    final K key;
    final int draw;
    Node<K> left;
    Node<K> right;

    Node(K key, int draw) {
        this.key = key;
        this.draw = draw;
    }

    public K key() {
        return key;
    }

    /** The number drawn: no node below this one has a higher one. */
    public int draw() {
        return draw;
    }

    public Node<K> left() {
        return left;
    }

    public Node<K> right() {
        return right;
    }
}
