package com.jk.explore.trierecursive;

/**
 * A trie: a tree of letters, in which a word is the way down from the top. The name comes from
 * "retrieval", and is usually spoken like "try".
 *
 * <p>Words with the same beginning share the nodes of that beginning. So everything that starts with a
 * few letters is in one place, and finding a word takes one step for each of its letters, however many
 * other words there are. The price is memory: every node has room for all 26 letters.
 *
 * <p>Written recursively: a word is its first letter, and then the rest of the word in the node below.
 * The calls go as deep as the word is long, so they cannot overflow the call stack.
 */
public final class RecursiveTrie {

    /** Words are made of the letters a to z. */
    static final int LETTERS = 26;

    private final Node root = new Node();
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

    /** The number of nodes, which is what the memory goes to. */
    public int nodes() {
        return nodes;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds a word. O(length of the word). @return false if it was there already */
    public boolean insert(String word) {
        check(word);
        longest = word.length() > longest ? word.length() : longest;
        int before = size;
        insert(root, word, 0);
        return size > before;
    }

    /** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
    public boolean contains(String word) {
        Node node = follow(root, word, 0);
        return node != null && node.word;
    }

    /** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
    public String suggest(String start, int most) {
        StringBuilder out = new StringBuilder();
        Node node = follow(root, start, 0);
        if (node != null) {
            suggest(node, new StringBuilder(start), most, out);
        }
        return out.toString();
    }

    /** Takes a word out, and the nodes that no other word needs. O(length of the word). @return false if it was not there */
    public boolean remove(String word) {
        if (!contains(word)) {
            return false;
        }
        size--;
        remove(root, word, 0);
        return true;
    }

    private static void check(String word) {
        if (word.isEmpty()) {
            throw new IllegalArgumentException("a word needs at least one letter");
        }
        for (int i = 0; i < word.length(); i++) {
            if (!isLetter(word.charAt(i))) {
                throw new IllegalArgumentException("only the letters a to z, not: " + word);
            }
        }
    }

    private static boolean isLetter(char c) {
        return c >= 'a' && c <= 'z';
    }

    /** The node at the end of some letters, or null. The letters before place i have been followed already. */
    private Node follow(Node node, String text, int i) {
        steps.enter();
        Node end = node;
        if (node != null && i < text.length()) {
            steps.look();
            end = isLetter(text.charAt(i)) ? follow(node.below(text.charAt(i)), text, i + 1) : null;
        }
        steps.exit();
        return end;
    }

    private void insert(Node node, String word, int i) {
        steps.enter();
        if (i == word.length()) {               // base case: all letters are used up
            size += node.word ? 0 : 1;
            node.word = true;
        } else {
            steps.look();
            int letter = word.charAt(i) - 'a';
            if (node.below[letter] == null) {
                node.below[letter] = new Node();
                nodes++;
            }
            insert(node.below[letter], word, i + 1);
        }
        steps.exit();
    }

    private int suggest(Node node, StringBuilder text, int most, StringBuilder out) {
        steps.enter();
        int left = most;
        if (node.word && left > 0) {
            out.append(out.length() > 0 ? ", " : "").append(text);
            left--;
        }
        for (int i = 0; i < LETTERS && left > 0; i++) {
            if (node.below[i] != null) {
                text.append((char) ('a' + i));
                left = suggest(node.below[i], text, left, out);
                text.setLength(text.length() - 1);
            }
        }
        steps.exit();
        return left;
    }

    /** Takes the rest of a word out below a node. @return true if no word needs the node any more */
    private boolean remove(Node node, String word, int i) {
        steps.enter();
        if (i == word.length()) {
            node.word = false;
        } else if (remove(node.below(word.charAt(i)), word, i + 1)) {
            node.below[word.charAt(i) - 'a'] = null;
            nodes--;
        }
        boolean useless = !node.word && !node.goesOn();
        steps.exit();
        return useless;
    }
}
