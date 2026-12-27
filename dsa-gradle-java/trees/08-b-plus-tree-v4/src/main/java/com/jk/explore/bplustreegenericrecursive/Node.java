package com.jk.explore.bplustreegenericrecursive;

/** A page of the tree: entries in order with a pointer to the next page, or in the higher rows, signposts to pages. */
public final class Node<K extends Comparable<K>, V> {

    final Object[] keys;
    final Object[] values;
    final Node<K, V>[] below;
    final boolean leaf;
    int count;
    Node<K, V> next;

    @SuppressWarnings("unchecked")
    Node(int most, boolean leaf) {
        this.keys = new Object[most];
        this.values = new Object[leaf ? most : 0];
        this.below = (Node<K, V>[]) new Node<?, ?>[leaf ? 0 : most + 1];
        this.leaf = leaf;
    }

    /** The number of keys on this page. */
    public int count() {
        return count;
    }

    @SuppressWarnings("unchecked")
    public K key(int i) {
        return (K) keys[i];
    }

    /** The value that belongs to key i, on a page of the lowest row. */
    @SuppressWarnings("unchecked")
    public V value(int i) {
        return (V) values[i];
    }

    /** True for a page of the lowest row, where the entries are. */
    public boolean isLeaf() {
        return leaf;
    }

    /** The page for the keys smaller than key i, and not smaller than key i - 1. */
    public Node<K, V> below(int i) {
        return below[i];
    }

    /** The next page of the lowest row, or null after the last. */
    public Node<K, V> next() {
        return next;
    }

    /** Moves the keys from place i on, and on a leaf their values, to make a gap for one more. */
    void makeRoom(int i) {
        for (int j = count; j > i; j--) {
            keys[j] = keys[j - 1];
            if (leaf) {
                values[j] = values[j - 1];
            }
        }
        count++;
    }

    void insertEntry(int i, K key, V value) {
        makeRoom(i);
        keys[i] = key;
        values[i] = value;
    }

    /** Puts a signpost at place i, and the page it points to on its right. */
    void insertSign(int i, K key, Node<K, V> right) {
        makeRoom(i);
        keys[i] = key;
        for (int j = count; j > i + 1; j--) {
            below[j] = below[j - 1];
        }
        below[i + 1] = right;
    }

    /** Takes out key i, and on a leaf its value. */
    void removeKey(int i) {
        count--;
        for (int j = i; j < count; j++) {
            keys[j] = keys[j + 1];
            if (leaf) {
                values[j] = values[j + 1];
            }
        }
        if (leaf) {
            values[count] = null;
        }
    }

    /** Takes out the page at place i. Call it after removeKey, when count has already gone down. */
    void removeBelow(int i) {
        for (int j = i; j <= count; j++) {
            below[j] = below[j + 1];
        }
        below[count + 1] = null;
    }
}
