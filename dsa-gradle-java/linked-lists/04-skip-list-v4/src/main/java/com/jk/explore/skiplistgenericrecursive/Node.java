package com.jk.explore.skiplistgenericrecursive;

/** A node: a key, its value, and one forward pointer for each level the node is on. */
final class Node<K extends Comparable<K>, V> {

    final K key;
    final V value;
    final Node<K, V>[] forward;

    Node(K key, V value, int levels) {
        this.key = key;
        this.value = value;
        this.forward = levels(levels);
    }

    /** An array of node pointers, all null. */
    @SuppressWarnings({"unchecked", "rawtypes"})
    static <K extends Comparable<K>, V> Node<K, V>[] levels(int n) {
        return (Node<K, V>[]) new Node[n];      // Java cannot create an array of a generic type directly
    }
}
