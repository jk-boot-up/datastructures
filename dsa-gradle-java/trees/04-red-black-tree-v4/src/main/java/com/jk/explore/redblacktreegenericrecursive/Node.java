package com.jk.explore.redblacktreegenericrecursive;

/** A node of the tree: a key, the two sides, and a colour. A new node is red. */
public final class Node<K extends Comparable<K>> {

    K key;
    Node<K> left;
    Node<K> right;
    boolean red = true;

    Node(K key) {
        this.key = key;
    }

    public K key() {
        return key;
    }

    public Node<K> left() {
        return left;
    }

    public Node<K> right() {
        return right;
    }

    public boolean isRed() {
        return red;
    }
}
