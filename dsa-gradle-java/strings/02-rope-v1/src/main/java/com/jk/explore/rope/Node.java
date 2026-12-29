package com.jk.explore.rope;

/** A node of the rope: at the bottom a piece of the text, and above that a joint with two nodes below it. */
final class Node {

    String source;                          // a piece is a window on some text that was typed once: these letters
    int start;                              // stay where they are, and only the window changes
    int length;                             // the letters of the piece, or of all pieces below the joint
    int pieces = 1;
    Node left;                              // null in a piece
    Node right;
    Node above;

    /** A piece. */
    Node(String source, int start, int length) {
        this.source = source;
        this.start = start;
        this.length = length;
    }

    /** A joint. */
    Node(Node left, Node right) {
        hang(left, right);
    }

    boolean isPiece() {
        return left == null;
    }

    /** Hangs two nodes below this joint, and adds up what is there. */
    void hang(Node left, Node right) {
        this.left = left;
        this.right = right;
        left.above = this;
        right.above = this;
        length = left.length + right.length;
        pieces = left.pieces + right.pieces;
    }

    /** Cuts a piece in two: this one keeps the first letters. @return the rest */
    Node cut(int letters) {
        Node rest = new Node(source, start + letters, length - letters);
        length = letters;
        return rest;
    }

    /** Whether one side has more than about two thirds of the pieces. */
    boolean leans() {
        return left != null && 3 * Math.max(left.pieces, right.pieces) > 2 * pieces + 3;
    }

    String text() {
        return source.substring(start, start + length);
    }
}
