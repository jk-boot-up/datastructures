package com.jk.explore.redblacktreegeneric;

/** The nodes passed on the way down, and which way was taken at each one. The last one added comes out first. */
final class Path<K extends Comparable<K>> {

    private final Object[] nodes;
    private final boolean[] wentLeft;
    private int length;

    Path(int most) {
        nodes = new Object[most];
        wentLeft = new boolean[most];
    }

    boolean isEmpty() {
        return length == 0;
    }

    void add(Node<K> node, boolean left) {
        nodes[length] = node;
        wentLeft[length++] = left;
    }

    boolean lastWentLeft() {
        return wentLeft[length - 1];
    }

    Node<K> removeLast() {
        @SuppressWarnings("unchecked")
        Node<K> node = (Node<K>) nodes[--length];
        return node;
    }
}
