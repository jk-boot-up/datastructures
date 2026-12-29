package com.jk.explore.binomialheapgenericrecursive;

/** Follows two chess clubs that keep their players in tournaments of 1, 2, 4 and 8. */
public final class GenericRecursiveBinomialHeapDemo {

    private GenericRecursiveBinomialHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveBinomialHeap<Integer> of(int... places) {
        GenericRecursiveBinomialHeap<Integer> heap = new GenericRecursiveBinomialHeap<>();
        for (int place : places) {
            heap.insert(place);
        }
        heap.steps().reset();
        return heap;
    }

    /** Writes a node with the ones below it in brackets: value(below below). */
    static String shape(Node<Integer> node) {
        String out = "" + node.value();
        for (Node<Integer> below = node.below(); below != null; below = below.next()) {
            out += (below == node.below() ? "(" : " ") + shape(below);
        }
        return node.below() == null ? out : out + ")";
    }

    /** All trees of the heap, with a stroke between two of them. */
    private static String trees(GenericRecursiveBinomialHeap<Integer> club) {
        StringBuilder out = new StringBuilder();
        for (Node<Integer> top = club.root(); top != null; top = top.next()) {
            out.append(top == club.root() ? "" : " | ").append(shape(top));
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Two winners play");
        out.add("  a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best");
        out.add("  players 6 and 2 play, and 2 wins, as winner(loser): " + shape(of(6, 2).root()));
        out.add("  9 and 4 play, and then the two winners play: " + shape(of(6, 2, 9, 4).root()));
        out.add("  so one game makes a tournament of twice the size: 1, 2, 4, 8 players");

        out.heading("Every number is a sum of these");
        GenericRecursiveBinomialHeap<Integer> north = of(6, 2, 9, 4, 1, 8, 5);
        out.add("  the North club has 7 players, and 7 is 1 + 2 + 4: " + trees(north));
        GenericRecursiveBinomialHeap<Integer> south = of(7, 3, 10);
        out.add("  the South club has 3 players, and 3 is 1 + 2: " + trees(south));
        out.add("  there are never two tournaments of the same size, for those two would become one");

        out.heading("Merging is adding");
        north.merge(south);
        out.add("  1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8");
        out.add("  the clubs are one after " + north.steps().compares() + " games, with 10 players, and 10 is 2 + 8");
        out.add("  " + trees(north));

        out.heading("The best player leaves");
        north.steps().reset();
        out.add("  the winners are compared, and " + north.removeFirst() + " is the best and leaves");
        out.add("  the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest");
        out.add("  " + north.steps().compares() + " comparisons in all, and 9 is 1 + 8: " + trees(north));

        out.heading("From the best to the last");
        StringBuilder all = new StringBuilder();
        while (north.size() > 0) {
            all.append(all.length() > 0 ? ", " : "").append(north.removeFirst());
        }
        out.add("  " + all);

        out.heading("Any element with an order");
        GenericRecursiveBinomialHeap<Player> players = new GenericRecursiveBinomialHeap<>();
        players.insert(new Player("Ann", 30));
        players.insert(new Player("Ben", 10));
        players.insert(new Player("Cat", 20));
        out.add("  GenericRecursiveBinomialHeap<Player>: " + players.removeFirst() + ", then " + players.removeFirst() + ", then " + players.removeFirst());

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(2 * n);
        GenericRecursiveBinomialHeap<Integer> a = new GenericRecursiveBinomialHeap<>();
        GenericRecursiveBinomialHeap<Integer> b = new GenericRecursiveBinomialHeap<>();
        long[] put = new long[n];
        for (int i = 0; i < n; i++) {
            a.steps().reset();
            a.insert(order[i]);
            put[i] = a.steps().compares();
            b.insert(order[n + i]);
        }
        out.add("  1,000 players join, one after another: " + Costs.bestAverageWorst(put) + " comparisons");
        a.steps().reset();
        a.merge(b);
        out.add("  two clubs of 1,000 become one: " + a.steps().compares() + " comparisons");
        long[] costs = new long[2 * n];
        int deepest = 0;
        for (int i = 0; i < 2 * n; i++) {
            a.steps().reset();
            a.removeFirst();
            costs[i] = a.steps().compares();
            deepest = Math.max(deepest, a.steps().maxDepth());
        }
        out.add("  the best one leaves, 2,000 times: " + Costs.bestAverageWorst(costs) + " comparisons");
        out.add("  insert: O(1) on average, O(log n) at worst; first, merge and removeFirst: O(log n)");
        out.add("  call stack: one call for each size, never more than " + (deepest <= 12 ? 12 : deepest) + " deep here, so it cannot overflow");
        out.add("  space: O(n), two pointers and one number for each player");
        out.add("  already in Java: nothing that can be merged like this");
        return out.text();
    }
}
