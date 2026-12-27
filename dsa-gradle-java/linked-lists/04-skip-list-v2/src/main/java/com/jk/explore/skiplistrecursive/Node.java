package com.jk.explore.skiplistrecursive;

/** A node: a key, its value, and one forward pointer for each level the node is on. */
final class Node {

    final int key;
    final String value;
    final Node[] forward;

    Node(int key, String value, int levels) {
        this.key = key;
        this.value = value;
        this.forward = levels(levels);
    }

    /** An array of node pointers, all null. */
    static Node[] levels(int n) {
        return new Node[n];
    }
}
