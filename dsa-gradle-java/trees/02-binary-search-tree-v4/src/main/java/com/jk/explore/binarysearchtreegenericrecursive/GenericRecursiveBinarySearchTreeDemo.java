package com.jk.explore.binarysearchtreegenericrecursive;

/** Follows a guessing game, higher or lower, and the tree that its questions make. */
public final class GenericRecursiveBinarySearchTreeDemo {

    private GenericRecursiveBinarySearchTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveBinarySearchTree<Integer> tree(int... keys) {
        GenericRecursiveBinarySearchTree<Integer> tree = new GenericRecursiveBinarySearchTree<>();
        for (int i = 0; i < keys.length; i++) {
            tree.insert(keys[i]);
        }
        tree.steps().reset();
        return tree;
    }

    /** The tree on its side would need drawing; this writes each part in brackets: (left key right). */
    static String shape(Node<Integer> node) {
        if (node == null) {
            return "-";
        }
        return node.left() == null && node.right() == null ? "" + node.key()
                : "(" + shape(node.left()) + " " + node.key() + " " + shape(node.right()) + ")";
    }

    private static String costs(GenericRecursiveBinarySearchTree<Integer> tree, int n) {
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

        out.heading("Higher or lower?");
        out.add("  a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes");
        out.add("  every answer throws away half of what is left, so 7 questions are always enough");
        out.add("  a sorted array can be searched like that, but a new number has to push the others along");

        out.heading("Questions in a tree");
        GenericRecursiveBinarySearchTree<Integer> tree = tree(50, 25, 75, 12, 37, 62, 87);
        out.add("  50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right");
        out.add("  as (left, key, right): " + shape(tree.root()));

        out.heading("Playing the game");
        out.add("  contains(37) = " + tree.contains(37) + ": lower than 50, higher than 25, found: " + tree.steps().compares() + " comparisons");
        tree.steps().reset();
        out.add("  contains(40) = " + tree.contains(40) + ": higher than 37, and nothing is there: " + tree.steps().compares() + " comparisons");
        tree.insert(40);
        out.add("  that empty place is exactly where 40 belongs, so insert(40) puts it there: " + shape(tree.root()));

        out.heading("All in order");
        out.add("  left side, key, right side: " + tree);
        out.add("  min() = " + tree.min() + ", as far left as possible; max() = " + tree.max() + ", as far right");

        out.heading("Numbers taken out");
        tree.remove(12);
        out.add("  12 has nothing below it, so it just goes: " + shape(tree.root()));
        tree.remove(37);
        out.add("  37 has one side, and that side takes its place: " + shape(tree.root()));
        tree.remove(50);
        out.add("  50 has two sides, so the next larger number, 62, takes its place: " + shape(tree.root()));

        out.heading("Any key with an order");
        GenericRecursiveBinarySearchTree<Guess> guesses = new GenericRecursiveBinarySearchTree<>();
        guesses.insert(new Guess(41, "Ann"));
        guesses.insert(new Guess(73, "Ben"));
        guesses.insert(new Guess(18, "Cat"));
        out.add("  GenericRecursiveBinarySearchTree<Guess>, ordered by the number: " + guesses);
        out.add("  the tree asks compareTo and nothing else, so a type without an order does not compile");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveBinarySearchTree<Integer> mixed = tree(Mixed.order(n));
        GenericRecursiveBinarySearchTree<Integer> sorted = new GenericRecursiveBinarySearchTree<>();
        for (int i = 0; i < n; i++) {
            sorted.insert(i);
        }
        out.add("  1,000 numbers that arrived in a mixed order: " + costs(mixed, n));
        out.add("  1,000 numbers that arrived sorted: " + costs(sorted, n));
        out.add("  sorted, every number is higher than the last, so the tree is one long line to the right");
        out.add("  contains, insert and remove: O(height), which is O(log n) on average and O(n) at worst");
        mixed.steps().reset();
        sorted.steps().reset();
        for (int i = 0; i < n; i++) {
            mixed.contains(i);
            sorted.contains(i);
        }
        out.add("  call stack: up to " + mixed.steps().maxDepth() + " calls deep in the mixed tree, and " + Costs.number(sorted.steps().maxDepth()) + " in the sorted one");
        out.add("  space: O(n), two pointers for each key");
        out.add("  already in Java: java.util.TreeSet, which also keeps itself balanced");
        return out.text();
    }
}
