package com.jk.explore.avltreegenericrecursive;

/** A node of the tree: a key, the two sides, and how many rows there are from here down. */
public final class Node<K extends Comparable<K>> {

    K key;
    Node<K> left;
    Node<K> right;
    int height = 1;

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

    public int height() {
        return height;
    }
}
