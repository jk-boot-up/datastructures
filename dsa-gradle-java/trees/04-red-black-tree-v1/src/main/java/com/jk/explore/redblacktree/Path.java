package com.jk.explore.redblacktree;

/** The nodes passed on the way down, and which way was taken at each one. The last one added comes out first. */
final class Path {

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

    void add(Node node, boolean left) {
        nodes[length] = node;
        wentLeft[length++] = left;
    }

    boolean lastWentLeft() {
        return wentLeft[length - 1];
    }

    Node removeLast() {
        Node node = (Node) nodes[--length];
        return node;
    }
}
