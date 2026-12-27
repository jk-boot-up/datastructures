package com.jk.explore.radixtree;

/**
 * A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one
 * way to go on.
 *
 * <p>In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut
 * in two only when a new word leaves its piece in the middle, and two nodes become one again when the
 * word that made them part is gone. So there are never twice as many nodes as words, however long the
 * words are.
 */
public final class RadixTree {

    private final Node root = new Node("", false);
    private int size;
    private int nodes = 1;
    private int longest;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    /** The number of words. */
    public int size() {
        return size;
    }

    /** The number of nodes, with the empty one at the top. */
    public int nodes() {
        return nodes;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds a word. O(length of the word). @return false if it was there already */
    public boolean insert(String word) {
        if (word.isEmpty()) {
            throw new IllegalArgumentException("a word needs at least one letter");
        }
        longest = word.length() > longest ? word.length() : longest;
        Node node = root;
        String rest = word;
        while (!rest.isEmpty()) {
            Node below = node.belowFor(rest.charAt(0));
            if (below == null) {                // no word goes on like this: the rest is one new piece
                below = new Node(rest, false);
                node.addBelow(below);
                nodes++;
            }
            int shared = shared(below.piece, rest);
            if (shared < below.piece.length()) {
                below.split(shared);
                nodes++;
            }
            node = below;
            rest = rest.substring(shared);
        }
        if (node.word) {
            return false;
        }
        node.word = true;
        size++;
        return true;
    }

    /** Is this a whole word of the tree? O(length of the word). */
    public boolean contains(String word) {
        Node node = root;
        String rest = word;
        while (!rest.isEmpty()) {
            node = node.belowFor(rest.charAt(0));
            if (node == null) {
                return false;
            }
            steps.visit();
            if (!rest.startsWith(node.piece)) {
                return false;
            }
            rest = rest.substring(node.piece.length());
        }
        return node.word;
    }

    /** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
    public String suggest(String start, int most) {
        Node node = root;
        String rest = start;
        StringBuilder text = new StringBuilder();       // the pieces on the way to the node
        while (!rest.isEmpty()) {
            node = node.belowFor(rest.charAt(0));
            if (node == null || !rest.startsWith(node.piece) && !node.piece.startsWith(rest)) {
                return "";
            }
            text.append(node.piece);
            rest = rest.length() > node.piece.length() ? rest.substring(node.piece.length()) : "";
        }
        StringBuilder out = new StringBuilder();
        Node[] path = new Node[longest + 2];    // the nodes above, to come back to
        int depth = 0;
        int found = 0;
        while (found < most) {
            if (node.word) {
                out.append(found++ > 0 ? ", " : "").append(text);
            }
            if (node.below != null) {
                path[depth++] = node;
                node = node.below;
            } else {
                while (depth > 0 && node.next == null) {        // back up to where something is left to do
                    text.setLength(text.length() - node.piece.length());
                    node = path[--depth];
                }
                if (depth == 0) {
                    break;
                }
                text.setLength(text.length() - node.piece.length());
                node = node.next;
            }
            text.append(node.piece);
        }
        return out.toString();
    }

    /** Takes a word out, and joins the pieces that no longer branch. O(length of the word). @return false if it was not there */
    public boolean remove(String word) {
        if (word.isEmpty() || !contains(word)) {
            return false;
        }
        size--;
        Node above = root;
        Node node = root;
        Node aboveThat = root;
        for (int i = 0; i < word.length(); i += node.piece.length()) {
            aboveThat = above;
            above = node;
            node = node.belowFor(word.charAt(i));
        }
        node.word = false;
        tidy(above, node);
        if (above != root) {
            tidy(aboveThat, above);             // it may have lost one of its two ways on
        }
        return true;
    }

    /** Takes away a node that is not a word and has nothing below it, or joins it with a single node below it. */
    private void tidy(Node above, Node node) {
        if (node.word) {
            return;
        }
        if (node.below == null) {
            above.removeBelow(node);
            nodes--;
        } else if (node.below.next == null) {
            node.join();
            nodes--;
        }
    }

    private static int shared(String a, String b) {
        int n = 0;
        while (n < a.length() && n < b.length() && a.charAt(n) == b.charAt(n)) {
            n++;
        }
        return n;
    }
}
