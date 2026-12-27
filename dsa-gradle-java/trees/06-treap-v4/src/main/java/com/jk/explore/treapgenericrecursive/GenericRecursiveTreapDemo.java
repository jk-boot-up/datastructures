package com.jk.explore.treapgenericrecursive;

/** Follows a ticket office whose tickets come in order, and the random numbers that keep its tree low. */
public final class GenericRecursiveTreapDemo {

    private GenericRecursiveTreapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes each part of the tree in brackets, (left key right), each key with the number it drew. */
    static String shape(Node<Integer> node) {
        if (node == null) {
            return "-";
        }
        String key = node.key() + ":" + node.draw();
        return node.left() == null && node.right() == null ? key
                : "(" + shape(node.left()) + " " + key + " " + shape(node.right()) + ")";
    }

    private static String costs(GenericRecursiveTreap<Integer> tree, int n) {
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

        out.heading("Tickets come in order");
        out.add("  a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly");
        out.add("  that is the worst order for a plain search tree, which becomes one long line");
        out.add("  tickets in a random order would make a low tree, but nobody can choose the order");

        out.heading("A number out of a hat");
        out.add("  so every ticket also draws a number, and a higher number goes above a lower one");
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        tree.insert(1, 40);
        tree.insert(2, 90);
        tree.insert(3, 10);
        out.add("  ticket 1 draws 40, 2 draws 90 and 3 draws 10");
        out.add("  as (left, ticket:draw, right): " + shape(tree.root()));
        out.add("  from left to right the tickets are in order; from top to bottom the draws go down");

        out.heading("A new ticket");
        tree.insert(4, 70);
        out.add("  ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left");
        out.add("  " + shape(tree.root()));

        out.heading("A lucky draw");
        tree.insert(5, 95);
        out.add("  ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left");
        out.add("  " + shape(tree.root()));
        tree.insert(6, 60);
        tree.insert(7, 80);
        out.add("  6 draws 60 and 7 draws 80: " + shape(tree.root()));

        out.heading("A ticket is finished");
        tree.remove(5);
        out.add("  ticket 5 leaves two parts, the smaller tickets and the larger ones");
        out.add("  they are merged: again and again, the top with the higher draw goes above: " + shape(tree.root()));
        tree.steps().reset();
        out.add("  contains(5) = " + tree.contains(5) + " and contains(6) = " + tree.contains(6) + "; the tickets left are " + tree);

        out.heading("The order they came in does not matter");
        GenericRecursiveTreap<Integer> other = new GenericRecursiveTreap<>();
        other.insert(7, 80);
        other.insert(3, 10);
        other.insert(6, 60);
        other.insert(1, 40);
        other.insert(4, 70);
        other.insert(2, 90);
        out.add("  the same tickets with the same draws, given out in another order: " + shape(other.root()));
        out.add("  it is the same tree, because only the draws decide who is above whom");

        out.heading("Any key with an order");
        GenericRecursiveTreap<Ticket> tickets = new GenericRecursiveTreap<>();
        tickets.insert(new Ticket(12, "Ann"));
        tickets.insert(new Ticket(10, "Ben"));
        tickets.insert(new Ticket(11, "Cat"));
        out.add("  GenericRecursiveTreap<Ticket>, ordered by number: " + tickets);

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        GenericRecursiveTreap<Integer> mixed = new GenericRecursiveTreap<>();
        GenericRecursiveTreap<Integer> sorted = new GenericRecursiveTreap<>();
        GenericRecursiveTreap<Integer> unlucky = new GenericRecursiveTreap<>();
        for (int i = 0; i < n; i++) {
            mixed.insert(order[i]);
            sorted.insert(i);
            unlucky.insert(i, i);
        }
        out.add("  1,000 tickets that arrived in a mixed order: " + costs(mixed, n));
        out.add("  1,000 tickets that arrived in order: " + costs(sorted, n));
        out.add("  1,000 tickets whose draws happen to be in order too: " + costs(unlucky, n));
        out.add("  no order of arrival can cause that bad day, only the draws, and they are next to impossible");
        out.add("  contains, insert and remove: best O(1) for the ticket at the top, average O(log n), worst O(n)");
        sorted.steps().reset();
        for (int i = 0; i < n; i++) {
            sorted.contains(i);
        }
        out.add("  call stack: one call for each row, " + sorted.steps().maxDepth() + " deep at most for the tickets that arrived in order");
        out.add("  space: O(n), two pointers and one drawn number for each ticket");
        out.add("  already in Java: nothing; ConcurrentSkipListSet also uses chance to stay fast");
        return out.text();
    }
}
