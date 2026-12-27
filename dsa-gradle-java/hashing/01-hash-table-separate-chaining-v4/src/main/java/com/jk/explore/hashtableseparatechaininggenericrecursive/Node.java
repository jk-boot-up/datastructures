package com.jk.explore.hashtableseparatechaininggenericrecursive;

/** One entry: a key, its value, and the next entry in the same chain. */
final class Node<K, V> {

    final K key;
    V value;
    Node<K, V> next;

    Node(K key, V value, Node<K, V> next) {
        this.key = key;
        this.value = value;
        this.next = next;
    }
}
