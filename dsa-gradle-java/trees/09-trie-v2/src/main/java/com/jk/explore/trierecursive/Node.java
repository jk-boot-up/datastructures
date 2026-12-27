package com.jk.explore.trierecursive;

/** A node of the trie: one way down for each letter, and whether a word ends here. */
public final class Node {

    final Node[] below = new Node[RecursiveTrie.LETTERS];
    boolean word;

    /** The node one letter further, or null. */
    public Node below(char letter) {
        return below[letter - 'a'];
    }

    /** True when the letters on the way to this node are a whole word. */
    public boolean isWord() {
        return word;
    }

    /** True when at least one word goes on from here. */
    boolean goesOn() {
        for (int i = 0; i < below.length; i++) {
            if (below[i] != null) {
                return true;
            }
        }
        return false;
    }
}
