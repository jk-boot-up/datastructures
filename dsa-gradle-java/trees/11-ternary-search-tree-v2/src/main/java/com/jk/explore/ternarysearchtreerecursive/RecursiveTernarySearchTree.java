package com.jk.explore.ternarysearchtreerecursive;

/**
 * A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.
 *
 * <p>A trie node has room for all 26 letters, and most of that room is empty. Here a node has one
 * letter and three ways on: left for a smaller letter in the same place, right for a larger one, and
 * the middle for the next letter of the word. It works for any letters, and the words stay in order.
 *
 * <p>The left and right ways make small search trees, so they have the weakness of search trees: words
 * that arrive in order make them long, and words in a mixed order keep them low.
 *
 * <p>Written recursively. A call goes one node further, so there are at most as many as the letters of
 * the word, and the letters tried in each place.
 */
public final class RecursiveTernarySearchTree {

    /** In a pattern, this stands for any letter. */
    public static final char ANY = '?';

    private Node root;
    private int size;
    private int nodes;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    /** The number of words. */
    public int size() {
        return size;
    }

    public int nodes() {
        return nodes;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds a word. Average O(length + log n), and at worst every letter is compared with all others in its place. @return false if it was there */
    public boolean insert(String word) {
        if (word.isEmpty() || word.indexOf(ANY) >= 0) {
            throw new IllegalArgumentException("a word needs at least one letter, and no " + ANY);
        }
        int before = size;
        root = insert(root, word, 0);
        return size > before;
    }

    private Node insert(Node node, String word, int i) {
        steps.enter();
        char letter = word.charAt(i);
        Node top = node;
        if (top == null) {
            top = new Node(letter);
            nodes++;
        }
        if (letter < top.letter) {
            top.left = insert(top.left, word, i);
        } else if (letter > top.letter) {
            top.right = insert(top.right, word, i);
        } else if (i + 1 < word.length()) {
            top.middle = insert(top.middle, word, i + 1);
        } else {                                // base case: the last letter has its node
            size += top.word ? 0 : 1;
            top.word = true;
        }
        steps.exit();
        return top;
    }

    /** Is this a whole word of the tree? Average O(length + log n). */
    public boolean contains(String word) {
        Node node = word.isEmpty() ? null : last(root, word, 0);
        return node != null && node.word;
    }

    /** The node of the last letter of a text that is not empty, or null. */
    private Node last(Node node, String text, int i) {
        steps.enter();
        Node last = null;
        if (node != null) {
            steps.compare();
            int way = text.charAt(i) - node.letter;
            if (way != 0) {
                last = last(way < 0 ? node.left : node.right, text, i);
            } else {
                last = i + 1 == text.length() ? node : last(node.middle, text, i + 1);
            }
        }
        steps.exit();
        return last;
    }

    /** The words that start with some letters, in order, separated by commas. */
    public String startingWith(String start) {
        StringBuilder out = new StringBuilder();
        if (start.isEmpty()) {
            walk(root, new StringBuilder(), null, out);
            return out.toString();
        }
        Node node = last(root, start, 0);
        if (node != null) {
            if (node.word) {
                out.append(start);
            }
            walk(node.middle, new StringBuilder(start), null, out);
        }
        return out.toString();
    }

    /** The words that fit a pattern in which {@link #ANY} stands for any one letter, in order, separated by commas. */
    public String matching(String pattern) {
        StringBuilder out = new StringBuilder();
        if (!pattern.isEmpty()) {
            walk(root, new StringBuilder(), pattern, out);
        }
        return out.toString();
    }

    /** Adds the words from a node on that fit the pattern; without a pattern, all of them. */
    private void walk(Node node, StringBuilder text, String pattern, StringBuilder out) {
        steps.enter();
        if (node != null) {
            int i = text.length();
            char wanted = pattern == null ? ANY : pattern.charAt(i);
            boolean last = pattern != null && i + 1 == pattern.length();
            if (wanted == ANY || wanted < node.letter) {
                walk(node.left, text, pattern, out);
            }
            if (wanted == ANY || wanted == node.letter) {
                text.append(node.letter);
                if (node.word && (pattern == null || last)) {
                    out.append(out.length() > 0 ? ", " : "").append(text);
                }
                if (!last) {
                    walk(node.middle, text, pattern, out);
                }
                text.setLength(i);
            }
            if (wanted == ANY || wanted > node.letter) {
                walk(node.right, text, pattern, out);
            }
        }
        steps.exit();
    }

    /** Takes a word out, and the nodes that no other word needs. Average O(length + log n). @return false if it was not there */
    public boolean remove(String word) {
        if (!contains(word)) {
            return false;
        }
        size--;
        root = remove(root, word, 0);
        return true;
    }

    private Node remove(Node node, String word, int i) {
        steps.enter();
        int way = word.charAt(i) - node.letter;
        if (way < 0) {
            node.left = remove(node.left, word, i);
        } else if (way > 0) {
            node.right = remove(node.right, word, i);
        } else if (i + 1 < word.length()) {
            node.middle = remove(node.middle, word, i + 1);
        } else {
            node.word = false;
        }
        Node top = node;
        if (!node.word && node.middle == null) {        // no word needs this letter any more
            top = joined(node.left, node.right);
            nodes--;
        }
        steps.exit();
        return top;
    }

    /** Makes one search tree of two, where every letter of the first is smaller than every letter of the second. */
    private static Node joined(Node smaller, Node larger) {
        if (smaller == null || larger == null) {
            return smaller == null ? larger : smaller;
        }
        Node smallest = larger;
        while (smallest.left != null) {
            smallest = smallest.left;
        }
        smallest.left = smaller;
        return larger;
    }
}
