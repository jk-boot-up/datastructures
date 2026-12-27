package com.jk.explore.radixtreerecursive;

/** A node of the tree: a piece of a word, and the first of the nodes below it. Nodes side by side are in order. */
public final class Node {

    String piece;
    boolean word;
    Node below;
    Node next;

    Node(String piece, boolean word) {
        this.piece = piece;
        this.word = word;
    }

    /** The letters this node adds. Two nodes side by side never begin with the same letter. */
    public String piece() {
        return piece;
    }

    /** True when the pieces on the way to this node make a whole word. */
    public boolean isWord() {
        return word;
    }

    /** The first node below this one, or null. */
    public Node below() {
        return below;
    }

    /** The next node beside this one, or null. */
    public Node next() {
        return next;
    }

    /** The node below whose piece begins with a letter, or null. */
    Node belowFor(char letter) {
        Node node = below;
        while (node != null && node.piece.charAt(0) < letter) {
            node = node.next;
        }
        return node != null && node.piece.charAt(0) == letter ? node : null;
    }

    void addBelow(Node node) {
        char letter = node.piece.charAt(0);
        if (below == null || below.piece.charAt(0) > letter) {
            node.next = below;
            below = node;
            return;
        }
        Node before = below;
        while (before.next != null && before.next.piece.charAt(0) < letter) {
            before = before.next;
        }
        node.next = before.next;
        before.next = node;
    }

    void removeBelow(Node node) {
        if (below == node) {
            below = node.next;
            return;
        }
        Node before = below;
        while (before.next != node) {
            before = before.next;
        }
        before.next = node.next;
    }

    /** Cuts the piece in two: the letters from place {@code at} on move to a new node below. */
    void split(int at) {
        Node rest = new Node(piece.substring(at), word);
        rest.below = below;
        piece = piece.substring(0, at);
        word = false;
        below = rest;
    }

    /** Takes in the only node below, the opposite of a split. */
    void join() {
        piece = piece + below.piece;
        word = below.word;
        below = below.below;
    }
}
