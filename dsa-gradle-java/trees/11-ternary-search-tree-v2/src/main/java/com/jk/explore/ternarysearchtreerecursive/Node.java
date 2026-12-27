package com.jk.explore.ternarysearchtreerecursive;

/** A node of the tree: one letter, and three ways on. */
public final class Node {

    final char letter;
    boolean word;
    Node left;
    Node middle;
    Node right;

    Node(char letter) {
        this.letter = letter;
    }

    public char letter() {
        return letter;
    }

    /** True when a word ends with this letter. */
    public boolean isWord() {
        return word;
    }

    /** For a smaller letter in the same place of the word. */
    public Node left() {
        return left;
    }

    /** For the next letter of the word, once this one fits. */
    public Node middle() {
        return middle;
    }

    /** For a larger letter in the same place of the word. */
    public Node right() {
        return right;
    }
}
