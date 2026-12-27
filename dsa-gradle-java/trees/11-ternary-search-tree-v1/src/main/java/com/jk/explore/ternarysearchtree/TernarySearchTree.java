package com.jk.explore.ternarysearchtree;

/**
 * A ternary search tree: a trie in which the letters that can follow are kept in a small search tree.
 *
 * <p>A trie node has room for all 26 letters, and most of that room is empty. Here a node has one
 * letter and three ways on: left for a smaller letter in the same place, right for a larger one, and
 * the middle for the next letter of the word. It works for any letters, and the words stay in order.
 *
 * <p>The left and right ways make small search trees, so they have the weakness of search trees: words
 * that arrive in order make them long, and words in a mixed order keep them low.
 */
public final class TernarySearchTree {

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
        Node above = null;
        Node node = root;
        int way = 0;                            // from above: below 0 for left, 0 for the middle, above 0 for right
        int i = 0;
        while (true) {
            char letter = word.charAt(i);
            if (node == null) {
                node = new Node(letter);
                nodes++;
                link(above, way, node);
            }
            above = node;
            way = letter - node.letter;
            if (way == 0 && ++i == word.length()) {
                break;
            }
            node = next(node, way);
        }
        if (node.word) {
            return false;
        }
        node.word = true;
        size++;
        return true;
    }

    private void link(Node above, int way, Node node) {
        if (above == null) {
            root = node;
        } else if (way < 0) {
            above.left = node;
        } else if (way > 0) {
            above.right = node;
        } else {
            above.middle = node;
        }
    }

    private static Node next(Node node, int way) {
        return way < 0 ? node.left : way > 0 ? node.right : node.middle;
    }

    /** Is this a whole word of the tree? Average O(length + log n). */
    public boolean contains(String word) {
        Node node = word.isEmpty() ? null : last(word);
        return node != null && node.word;
    }

    /** The node of the last letter of a text that is not empty, or null. */
    private Node last(String text) {
        Node node = root;
        int i = 0;
        while (node != null) {
            steps.compare();
            int way = text.charAt(i) - node.letter;
            if (way == 0 && ++i == text.length()) {
                return node;
            }
            node = next(node, way);
        }
        return null;
    }

    /** The words that start with some letters, in order, separated by commas. */
    public String startingWith(String start) {
        StringBuilder out = new StringBuilder();
        if (start.isEmpty()) {
            walk(root, new StringBuilder(), null, out);
            return out.toString();
        }
        Node node = last(start);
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
    private static void walk(Node start, StringBuilder text, String pattern, StringBuilder out) {
        Waiting waiting = start == null ? null : new Waiting(start, text.length(), false, null);
        while (waiting != null) {
            Node node = waiting.node;
            int i = waiting.length;
            boolean leftIsDone = waiting.leftIsDone;
            waiting = waiting.below;
            char wanted = pattern == null ? ANY : pattern.charAt(i);
            if (!leftIsDone) {                  // the right side goes in first, so that it comes out last
                if (node.right != null && (wanted == ANY || wanted > node.letter)) {
                    waiting = new Waiting(node.right, i, false, waiting);
                }
                if (wanted == ANY || wanted == node.letter) {
                    waiting = new Waiting(node, i, true, waiting);
                }
                if (node.left != null && (wanted == ANY || wanted < node.letter)) {
                    waiting = new Waiting(node.left, i, false, waiting);
                }
                continue;
            }
            text.setLength(i);
            text.append(node.letter);
            boolean last = pattern != null && i + 1 == pattern.length();
            if (node.word && (pattern == null || last)) {
                out.append(out.length() > 0 ? ", " : "").append(text);
            }
            if (node.middle != null && !last) {
                waiting = new Waiting(node.middle, i + 1, false, waiting);
            }
        }
    }

    /** Takes a word out, and the nodes that no other word needs. Average O(length + log n). @return false if it was not there */
    public boolean remove(String word) {
        if (!contains(word)) {
            return false;
        }
        size--;
        // On the way down, remember the highest node from which on every node serves this word alone.
        Node cut = root;
        Node aboveCut = null;
        int wayToCut = 0;
        int alone = 0;                          // the number of nodes from there on
        Node above = null;
        int wayHere = 0;
        Node node = root;
        int i = 0;
        while (true) {
            boolean onlyLetter = node.left == null && node.right == null;
            if (alone == 0 || wayHere != 0 || above.word || !onlyLetter) {
                cut = node;
                aboveCut = above;
                wayToCut = wayHere;
                alone = 0;
            }
            alone++;
            int way = word.charAt(i) - node.letter;
            if (way == 0 && ++i == word.length()) {
                break;
            }
            above = node;
            wayHere = way;
            node = next(node, way);
        }
        node.word = false;
        if (node.middle == null) {
            link(aboveCut, wayToCut, joined(cut.left, cut.right));
            nodes -= alone;
        }
        return true;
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
