package com.jk.explore.intervaltreegeneric;

/** A node of the tree: an interval, the latest end in its part of the tree, and the two sides. */
public final class Node<K extends Comparable<K>> {

    K start;
    K end;
    K latest;
    Node<K> left;
    Node<K> right;
    Node<K> above;

    Node(K start, K end) {
        this.start = start;
        this.end = end;
        this.latest = end;
    }

    public K start() {
        return start;
    }

    public K end() {
        return end;
    }

    /** The latest end of this interval and of all those below it. */
    public K latest() {
        return latest;
    }

    public Node<K> left() {
        return left;
    }

    public Node<K> right() {
        return right;
    }
}
