package com.jk.explore.btreegenericrecursive;

/** A node of the tree, which is a drawer with several keys in order, and a node below on each side of every key. */
public final class Node<K extends Comparable<K>> {

    final Object[] keys;
    final Node<K>[] below;
    final boolean leaf;
    int count;

    @SuppressWarnings("unchecked")
    Node(int most, boolean leaf) {
        this.keys = new Object[most];
        this.below = (Node<K>[]) new Node<?>[leaf ? 0 : most + 1];
        this.leaf = leaf;
    }

    /** The number of keys in this node. */
    public int count() {
        return count;
    }

    @SuppressWarnings("unchecked")
    public K key(int i) {
        return (K) keys[i];
    }

    /** True for a node of the lowest row, which has nothing below it. */
    public boolean isLeaf() {
        return leaf;
    }

    /** The node to the left of key i, or for i = count, to the right of the last key. */
    public Node<K> below(int i) {
        return below[i];
    }

    void insertKey(int i, K key) {
        for (int j = count; j > i; j--) {
            keys[j] = keys[j - 1];
        }
        keys[i] = key;
        count++;
    }

    K removeKey(int i) {
        K key = key(i);
        count--;
        for (int j = i; j < count; j++) {
            keys[j] = keys[j + 1];
        }
        return key;
    }

    /** Puts a node at place i. Call it after insertKey, when count has already gone up. */
    void insertBelow(int i, Node<K> node) {
        for (int j = count; j > i; j--) {
            below[j] = below[j - 1];
        }
        below[i] = node;
    }

    /** Takes out the node at place i. Call it after removeKey, when count has already gone down. */
    Node<K> removeBelow(int i) {
        Node<K> node = below[i];
        for (int j = i; j <= count; j++) {
            below[j] = below[j + 1];
        }
        below[count + 1] = null;
        return node;
    }
}
