package com.jk.explore.radixtreerecursive;

/**
 * A radix tree: a trie that stores a whole piece of a word in one node, for as long as there is only one
 * way to go on.
 *
 * <p>In a trie, every letter has a node of its own, even where nothing branches off. Here a node is cut
 * in two only when a new word leaves its piece in the middle, and two nodes become one again when the
 * word that made them part is gone. So there are never twice as many nodes as words, however long the
 * words are.
 *
 * <p>Written recursively: a word is a piece, and then the rest of the word below it. There are at most
 * as many calls as the word has letters, so they cannot overflow the call stack.
 */
public final class RecursiveRadixTree {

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
        int before = size;
        insert(root, word);
        return size > before;
    }

    private void insert(Node node, String rest) {
        steps.enter();
        if (rest.isEmpty()) {                   // base case: the word ends at this node
            size += node.word ? 0 : 1;
            node.word = true;
        } else {
            Node below = node.belowFor(rest.charAt(0));
            if (below == null) {
                below = new Node(rest, false);
                node.addBelow(below);
                nodes++;
            }
            int shared = shared(below.piece, rest);
            if (shared < below.piece.length()) {
                below.split(shared);
                nodes++;
            }
            insert(below, rest.substring(shared));
        }
        steps.exit();
    }

    /** Is this a whole word of the tree? O(length of the word). */
    public boolean contains(String word) {
        return contains(root, word);
    }

    private boolean contains(Node node, String rest) {
        steps.enter();
        boolean found = false;
        if (rest.isEmpty()) {
            found = node.word;
        } else {
            Node below = node.belowFor(rest.charAt(0));
            if (below != null) {
                steps.visit();
                found = rest.startsWith(below.piece) && contains(below, rest.substring(below.piece.length()));
            }
        }
        steps.exit();
        return found;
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
        suggest(node, text, most, out);
        return out.toString();
    }

    /** Adds the words from a node on. @return how many may still follow */
    private int suggest(Node node, StringBuilder text, int most, StringBuilder out) {
        steps.enter();
        int left = most;
        if (node.word && left > 0) {
            out.append(out.length() > 0 ? ", " : "").append(text);
            left--;
        }
        for (Node below = node.below; below != null && left > 0; below = below.next) {
            text.append(below.piece);
            left = suggest(below, text, left, out);
            text.setLength(text.length() - below.piece.length());
        }
        steps.exit();
        return left;
    }

    /** Takes a word out, and joins the pieces that no longer branch. O(length of the word). @return false if it was not there */
    public boolean remove(String word) {
        if (word.isEmpty() || !contains(word)) {
            return false;
        }
        size--;
        remove(root, word);
        return true;
    }

    private void remove(Node node, String rest) {
        steps.enter();
        if (rest.isEmpty()) {
            node.word = false;
        } else {
            Node below = node.belowFor(rest.charAt(0));
            remove(below, rest.substring(below.piece.length()));
            tidy(node, below);
        }
        steps.exit();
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
