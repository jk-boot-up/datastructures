package com.jk.explore.avltreegenericrecursive;

/** Follows the game of higher or lower when the numbers arrive in order, and a tree that stays fair. */
public final class GenericRecursiveAvlTreeDemo {

    private GenericRecursiveAvlTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveAvlTree<Integer> tree(int... keys) {
        GenericRecursiveAvlTree<Integer> tree = new GenericRecursiveAvlTree<>();
        for (int i = 0; i < keys.length; i++) {
            tree.insert(keys[i]);
        }
        return tree;
    }

    /** Writes each part of the tree in brackets: (left key right). */
    static String shape(Node<Integer> node) {
        if (node == null) {
            return "-";
        }
        return node.left() == null && node.right() == null ? "" + node.key()
                : "(" + shape(node.left()) + " " + node.key() + " " + shape(node.right()) + ")";
    }

    private static String costs(GenericRecursiveAvlTree<Integer> tree, int n) {
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            tree.steps().reset();
            tree.contains(i);
            costs[i] = tree.steps().compares();
        }
        return Costs.bestAverageWorst(costs) + " comparisons";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("An unfair game");
        out.add("  in the game of higher or lower, a good first question splits the numbers in two halves");
        out.add("  but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?");
        out.add("  each number hangs to the right of the last, so finding 7 takes 7 questions");

        out.heading("A rule that keeps it fair");
        out.add("  at every number, the left and right sides may differ by one row at most");
        GenericRecursiveAvlTree<Integer> tree = tree(1, 2);
        out.add("  1 and 2, as (left, key, right): " + shape(tree.root()) + ", no rows on the left and one on the right, which is allowed");

        out.heading("One turn");
        out.add("  3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right");
        tree.insert(3);
        out.add("  so 2 comes up and 1 goes down on its left: " + shape(tree.root()));
        out.add("  the order is still 1, 2, 3; only the first question has changed");

        out.heading("The other numbers arrive");
        for (int i = 4; i <= 7; i++) {
            tree.insert(i);
            out.add("  " + i + " arrives: " + shape(tree.root()));
        }
        tree.steps().reset();
        tree.contains(7);
        out.add("  finding 7 now takes " + tree.steps().compares() + " questions, not 7");

        out.heading("Two turns");
        GenericRecursiveAvlTree<Integer> bent = tree(10, 30);
        out.add("  10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside");
        bent.insert(20);
        out.add("  one turn puts 20 above 30, and a second puts it above 10: " + shape(bent.root()));

        out.heading("Numbers taken out");
        tree.remove(1);
        tree.remove(3);
        out.add("  without 1 and 3: " + shape(tree.root()));
        tree.remove(2);
        out.add("  without 2 the left of 4 is empty and the right has two rows, so 6 comes up: " + shape(tree.root()));

        out.heading("Any key with an order");
        GenericRecursiveAvlTree<Player> players = new GenericRecursiveAvlTree<>();
        players.insert(new Player("Ann", 31));
        players.insert(new Player("Ben", 9));
        players.insert(new Player("Cat", 54));
        out.add("  GenericRecursiveAvlTree<Player>, ordered by name: " + players);
        out.add("  they came in order of name, and the first question is still the middle one: " + players.root().key());

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveAvlTree<Integer> mixed = tree(Mixed.order(n));
        GenericRecursiveAvlTree<Integer> sorted = new GenericRecursiveAvlTree<>();
        for (int i = 0; i < n; i++) {
            sorted.insert(i);
        }
        long mixedTurns = mixed.steps().turns();
        long sortedTurns = sorted.steps().turns();
        out.add("  1,000 numbers that arrived in a mixed order: " + costs(mixed, n));
        out.add("  1,000 numbers that arrived sorted: " + costs(sorted, n));
        out.add("  a plain search tree needs 1,000 comparisons for the worst of the sorted ones");
        out.add("  the price: " + mixedTurns + " turns while the mixed ones arrived, and " + sortedTurns + " for the sorted ones, each O(1)");
        out.add("  contains, insert and remove: O(log n) on average and at worst; best O(1), when the root is the one sought");
        sorted.steps().reset();
        sorted.contains(n);
        out.add("  call stack: " + sorted.steps().maxDepth() + " calls deep to look for a number beyond the last one");
        out.add("  it cannot overflow: even a million numbers never make more than 28 rows");
        out.add("  space: O(n), two pointers and a height for each key");
        out.add("  already in Java: java.util.TreeSet does the same job, with a red-black tree inside");
        return out.text();
    }
}
