package com.jk.explore.binarysearchtreegenericrecursive;

/** A node of the tree: a key, with every smaller key on its left and every larger key on its right. */
public final class Node<K extends Comparable<K>> {

    K key;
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
