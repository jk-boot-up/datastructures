package com.jk.explore.splaytreegeneric;

/** A node of the tree: a key and the two sides. Nothing else is stored to keep the tree in shape. */
public final class Node<K extends Comparable<K>> {

    final K key;
    Node<K> left;
    Node<K> right;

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
}
