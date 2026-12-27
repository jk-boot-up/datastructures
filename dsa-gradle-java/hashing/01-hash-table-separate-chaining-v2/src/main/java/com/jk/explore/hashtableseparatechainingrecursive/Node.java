package com.jk.explore.hashtableseparatechainingrecursive;

/** One entry: a key, its value, and the next entry in the same chain. */
final class Node {

    final String key;
    String value;
    Node next;

    Node(String key, String value, Node next) {
        this.key = key;
        this.value = value;
        this.next = next;
    }
}
