package com.jk.explore.redblacktreegenericrecursive;

/** Follows a dictionary that is typed in from A to Z, the worst order there is for a plain search tree. */
public final class GenericRecursiveRedBlackTreeDemo {

    private GenericRecursiveRedBlackTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes each part of the tree in brackets, (left key right), with a star after a red key. */
    static String shape(Node<String> node) {
        if (node == null) {
            return "-";
        }
        String key = node.key() + (node.isRed() ? "*" : "");
        return node.left() == null && node.right() == null ? key
                : "(" + shape(node.left()) + " " + key + " " + shape(node.right()) + ")";
    }

    private static int rows(Node<String> node) {
        if (node == null) {
            return 0;
        }
        int left = rows(node.left());
        int right = rows(node.right());
        return 1 + (left > right ? left : right);
    }

    /** The black words on the way from the top to the first empty place; the rule says all ways have as many. */
    private static int blacks(GenericRecursiveRedBlackTree<String> tree) {
        int blacks = 0;
        for (Node<String> node = tree.root(); node != null; node = node.left()) {
            blacks += node.isRed() ? 0 : 1;
        }
        return blacks;
    }

    /** One of 1,000 made-up words, w000 to w999, which are in order. */
    private static String word(int i) {
        return "w" + i / 100 + i / 10 % 10 + i % 10;
    }

    private static String costs(GenericRecursiveRedBlackTree<String> tree, int n) {
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            tree.steps().reset();
            tree.contains(word(i));
            costs[i] = tree.steps().compares();
        }
        return Costs.bestAverageWorst(costs) + " comparisons";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A dictionary typed in from A to Z");
        out.add("  in a plain search tree, every new word would hang to the right of the last");
        out.add("  the tree would be one long line, and the last word would take a look at every other");

        out.heading("Two colours, two rules");
        out.add("  every word is red or black");
        out.add("  a red word never has a red word directly below it");
        out.add("  every way down from the top passes the same number of black words");
        out.add("  so one way can be at most twice as long as another: black, red, black, red beside black, black");

        out.heading("New words come in red");
        GenericRecursiveRedBlackTree<String> tree = new GenericRecursiveRedBlackTree<>();
        tree.insert("ant");
        tree.insert("bee");
        out.add("  a red word does not change the number of black ones, so only the first rule can break");
        out.add("  ant and bee, as (left, word, right), with a star for red: " + shape(tree.root()));

        out.heading("Two reds in a row: turn");
        tree.insert("cat");
        out.add("  cat comes below bee, and both are red, so bee comes up and turns black");
        out.add("  " + shape(tree.root()));

        out.heading("Reds on both sides: change colours");
        tree.insert("dog");
        out.add("  dog comes below cat, and both are red, but ant is red as well");
        out.add("  ant and cat turn black, and nothing has to move: " + shape(tree.root()));

        out.heading("The next words");
        tree.insert("eel");
        out.add("  eel: " + shape(tree.root()));
        tree.insert("fox");
        out.add("  fox: " + shape(tree.root()));
        tree.insert("gnu");
        out.add("  gnu: " + shape(tree.root()));
        tree.insert("hen");
        out.add("  hen: " + shape(tree.root()));
        out.add("  " + tree.size() + " words in " + rows(tree.root()) + " rows, with " + blacks(tree) + " black words on every way down");
        tree.steps().reset();
        tree.contains("hen");
        out.add("  hen, the last word typed in, is found after " + tree.steps().compares() + " comparisons");

        out.heading("Words taken out");
        tree.remove("hen");
        out.add("  hen is red, so it just goes: " + shape(tree.root()));
        tree.remove("ant");
        out.add("  ant is black, so the ways through it are now one black short, and colours change to make up for it");
        out.add("  " + shape(tree.root()));

        out.heading("Any key with an order");
        GenericRecursiveRedBlackTree<Entry> entries = new GenericRecursiveRedBlackTree<>();
        entries.insert(new Entry("oak", "a tree"));
        entries.insert(new Entry("elm", "another tree"));
        entries.insert(new Entry("ivy", "a climber"));
        out.add("  GenericRecursiveRedBlackTree<Entry>, ordered by the word: " + entries);

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveRedBlackTree<String> mixed = new GenericRecursiveRedBlackTree<>();
        GenericRecursiveRedBlackTree<String> sorted = new GenericRecursiveRedBlackTree<>();
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            mixed.insert(word(order[i]));
            sorted.insert(word(i));
        }
        long mixedTurns = mixed.steps().turns();
        long sortedTurns = sorted.steps().turns();
        out.add("  1,000 words that arrived in a mixed order: " + costs(mixed, n));
        out.add("  1,000 words that arrived from A to Z: " + costs(sorted, n));
        out.add("  a plain search tree needs 1,000 comparisons for the last of those");
        out.add("  turns made: " + mixedTurns + " for the mixed words and " + sortedTurns + " for the sorted ones, never more than two for each new word");
        out.add("  contains, insert and remove: O(log n) on average and at worst; best O(1), when the first word is the one sought");
        sorted.steps().reset();
        sorted.contains("zebra");
        out.add("  call stack: " + sorted.steps().maxDepth() + " calls deep to look for a word beyond the last one");
        out.add("  it cannot overflow: a million words never make more than 39 rows");
        out.add("  space: O(n), two pointers and one colour for each word");
        out.add("  already in Java: java.util.TreeMap and TreeSet are red-black trees");
        return out.text();
    }
}
