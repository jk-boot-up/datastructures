package com.jk.explore.trie;

/**
 * A trie: a tree of letters, in which a word is the way down from the top. The name comes from
 * "retrieval", and is usually spoken like "try".
 *
 * <p>Words with the same beginning share the nodes of that beginning. So everything that starts with a
 * few letters is in one place, and finding a word takes one step for each of its letters, however many
 * other words there are. The price is memory: every node has room for all 26 letters.
 */
public final class Trie {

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
        Node node = root;
        for (int i = 0; i < word.length(); i++) {
            steps.look();
            int letter = word.charAt(i) - 'a';
            if (node.below[letter] == null) {
                node.below[letter] = new Node();
                nodes++;
            }
            node = node.below[letter];
        }
        if (node.word) {
            return false;
        }
        node.word = true;
        size++;
        return true;
    }

    /** Is this a whole word of the trie? O(length of the word), and less when its beginning is not there. */
    public boolean contains(String word) {
        Node node = follow(word);
        return node != null && node.word;
    }

    /** The words that start with some letters, in order, separated by commas, but no more than {@code most}. */
    public String suggest(String start, int most) {
        StringBuilder out = new StringBuilder();
        Node node = follow(start);
        if (node == null || most <= 0) {
            return "";
        }
        // The way down is kept in path and in text. When a node has no more letters to offer, the walk
        // goes back up by one, and carries on after the letter it came from.
        Node[] path = new Node[longest - start.length() + 1];
        StringBuilder text = new StringBuilder(start);
        int found = 0;
        int depth = 0;
        int letter = 0;
        path[0] = node;
        if (node.word) {
            out.append(text);
            found++;
        }
        while (found < most) {
            while (letter < LETTERS && path[depth].below[letter] == null) {
                letter++;
            }
            if (letter < LETTERS) {
                path[depth + 1] = path[depth].below[letter];
                depth++;
                text.append((char) ('a' + letter));
                if (path[depth].word) {
                    out.append(found++ > 0 ? ", " : "").append(text);
                }
                letter = 0;
            } else if (depth == 0) {
                break;
            } else {
                letter = text.charAt(text.length() - 1) - 'a' + 1;
                text.setLength(text.length() - 1);
                depth--;
            }
        }
        return out.toString();
    }

    /** Takes a word out, and the nodes that no other word needs. O(length of the word). @return false if it was not there */
    public boolean remove(String word) {
        if (!contains(word)) {
            return false;
        }
        size--;
        Node lastNeeded = root;                 // the lowest node on the way that another word needs
        int cut = 0;                            // and the place in the word after which nothing is needed
        Node node = root;
        for (int i = 0; i < word.length(); i++) {
            if (node.word || branches(node)) {
                lastNeeded = node;
                cut = i;
            }
            node = node.below(word.charAt(i));
        }
        node.word = false;
        if (!node.goesOn()) {
            lastNeeded.below[word.charAt(cut) - 'a'] = null;
            nodes -= word.length() - cut;
        }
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

    /** The node at the end of some letters, or null. */
    private Node follow(String text) {
        Node node = root;
        for (int i = 0; i < text.length() && node != null; i++) {
            steps.look();
            node = isLetter(text.charAt(i)) ? node.below(text.charAt(i)) : null;
        }
        return node;
    }

    private static boolean branches(Node node) {
        int ways = 0;
        for (int i = 0; i < LETTERS; i++) {
            ways += node.below[i] == null ? 0 : 1;
        }
        return ways > 1;
    }
}
