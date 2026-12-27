package com.jk.explore.ternarysearchtreerecursive;

/** Follows a spell-checker: is it a word, and if not, what could it have been? */
public final class RecursiveTernarySearchTreeDemo {

    private RecursiveTernarySearchTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a node as (left letter>middle right), with a star when a word ends there. */
    static String shape(Node node) {
        if (node == null) {
            return "-";
        }
        String letter = node.letter() + (node.isWord() ? "*" : "");
        String middle = node.middle() == null ? "" : ">" + shape(node.middle());
        return node.left() == null && node.right() == null ? letter + middle
                : "(" + shape(node.left()) + " " + letter + middle + " " + shape(node.right()) + ")";
    }

    /** One of 1,000 made-up words that end in "ing", from aaaing to jjjing. */
    private static String word(int i) {
        return "" + (char) ('a' + i / 100) + (char) ('a' + i / 10 % 10) + (char) ('a' + i % 10) + "ing";
    }

    private static String costs(RecursiveTernarySearchTree words, int n) {
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            words.steps().reset();
            words.contains(word(i));
            costs[i] = words.steps().compares();
        }
        return Costs.bestAverageWorst(costs) + " letters compared";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A word list that must be small");
        out.add("  a spell-checker needs a list of all words, and a trie finds any of them in a few steps");
        out.add("  but each node of a trie has 26 places for the next letter, and nearly all are empty");

        out.heading("One letter, three ways on");
        RecursiveTernarySearchTree words = new RecursiveTernarySearchTree();
        words.insert("then");
        out.add("  here a node has one letter; when it fits, go on in the middle: " + shape(words.root()));
        words.insert("than");
        out.add("  than fits up to e, where it needs an a: smaller, so to the left of e");
        out.add("  as (left letter>middle right), with a star where a word ends: " + shape(words.root()));
        words.insert("thin");
        words.insert("this");
        out.add("  thin needs an i, to the right of e, and this an s, to the right of its n: " + shape(words.root()));
        words.insert("she");
        words.insert("we");
        out.add("  she and we: " + shape(words.root()));

        out.heading("Is it a word?");
        words.steps().reset();
        out.add("  contains(this) = " + words.contains("this") + " after comparing " + words.steps().compares() + " letters: t, h, e, i, n, s");
        words.steps().reset();
        out.add("  contains(thus) = " + words.contains("thus") + " after " + words.steps().compares() + ": nothing is to the right of i");

        out.heading("What could it have been?");
        out.add("  someone could not read a letter: th?n fits " + words.matching("th?n"));
        out.add("  thi? fits " + words.matching("thi?") + "; ??? fits " + words.matching("???"));
        out.add("  at a question mark the search goes all three ways, and otherwise only one");
        out.add("  words that start with th, in order: " + words.startingWith("th"));

        out.heading("A word taken out");
        words.remove("then");
        out.add("  without then, a and i are joined, and " + words.nodes() + " nodes are left: " + shape(words.root()));

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveTernarySearchTree mixed = new RecursiveTernarySearchTree();
        RecursiveTernarySearchTree sorted = new RecursiveTernarySearchTree();
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            mixed.insert(word(order[i]));
            sorted.insert(word(i));
        }
        out.add("  1,000 words that arrived in a mixed order: " + costs(mixed, n));
        out.add("  1,000 words that arrived from A to Z: " + costs(sorted, n));
        out.add("  in order, each new letter goes to the right of the last, and the letters of one place make a line");
        out.add("  contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)");
        out.add("  best O(1), when the first letter is already missing");
        sorted.steps().reset();
        sorted.contains(word(n - 1));
        out.add("  call stack: one call for each letter compared, " + sorted.steps().maxDepth() + " deep for the last word from A to Z");
        out.add("  space: " + Costs.number(sorted.nodes()) + " nodes, as many as a trie, but with 3 ways on in each instead of 26");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
