package com.jk.explore.bplustreegenericrecursive;

/** Follows a bank that is asked for every payment between two days of the year. */
public final class GenericRecursiveBPlusTreeDemo {

    private GenericRecursiveBPlusTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a page of entries as [its days], and a page of signposts as (page signpost page ...). */
    static String shape(Node<Integer, String> node) {
        StringBuilder out = new StringBuilder(node.isLeaf() ? "[" : "(");
        for (int i = 0; i <= node.count(); i++) {
            if (!node.isLeaf()) {
                out.append(shape(node.below(i))).append(i < node.count() ? " " : "");
            }
            if (i < node.count()) {
                out.append(node.key(i)).append(node.isLeaf() && i == node.count() - 1 ? "" : " ");
            }
        }
        return out.append(node.isLeaf() ? "]" : ")").toString();
    }

    /** Collects what a range shows as text. */
    static String entries(GenericRecursiveBPlusTree<Integer, String> tree, int from, int to) {
        StringBuilder text = new StringBuilder();
        tree.range(from, to, (day, payment) -> text.append(text.length() > 0 ? ", " : "").append(day).append(" ").append(payment));
        return text.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Everything from this day to that day");
        out.add("  a bank keeps every payment under its day of the year, 1 to 365");
        out.add("  people rarely ask for one payment; they ask for all of them between two days");
        out.add("  so finding the first one must be quick, and so must going on to the next, and the next");

        out.heading("Pages, and signposts to pages");
        GenericRecursiveBPlusTree<Integer, String> tree = new GenericRecursiveBPlusTree<>(3);
        tree.put(12, "books");
        tree.put(5, "rent");
        tree.put(20, "shoes");
        out.add("  our pages are small, with room for 3 payments: " + shape(tree.root()));
        tree.put(33, "bread");
        out.add("  day 33 does not fit, so the page is split: " + shape(tree.root()));
        out.add("  the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right");
        out.add("  the payment of day 12 is still below, with all the others");

        out.heading("More payments");
        tree.put(36, "rent");
        tree.put(41, "train");
        tree.put(48, "lamp");
        tree.put(54, "soap");
        tree.put(64, "rent");
        tree.put(70, "chair");
        out.add("  " + shape(tree.root()));
        out.add("  every payment is in the lowest row, and each page there points to the page after it");

        out.heading("One day");
        tree.steps().reset();
        out.add("  get(41) = " + tree.get(41) + ", after opening " + tree.steps().opens() + " pages, one in each row");
        out.add("  get(42) = " + tree.get(42));

        out.heading("From day 30 to day 60");
        tree.steps().reset();
        out.add("  " + entries(tree, 30, 60));
        out.add("  " + tree.steps().opens() + " pages opened: " + tree.height() + " on the way down, and the others by reading on to the next page");

        out.heading("A payment taken back");
        tree.remove(36);
        out.add("  without 36: " + shape(tree.root()));
        tree.remove(41);
        tree.remove(48);
        out.add("  without 41 and 48: " + shape(tree.root()));
        out.add("  a signpost may keep a day that is gone, because it still points the right way");
        out.add("  from 1 to 365: " + entries(tree, 1, 365));

        out.heading("Any key with an order, and any value");
        GenericRecursiveBPlusTree<Day, Integer> amounts = new GenericRecursiveBPlusTree<>(3);
        amounts.put(new Day(3, 1), 700);
        amounts.put(new Day(2, 14), 25);
        amounts.put(new Day(3, 9), 60);
        amounts.put(new Day(4, 1), 700);
        int[] total = {0};
        int payments = amounts.range(new Day(3, 1), new Day(3, 31), (day, amount) -> total[0] += amount);
        out.add("  GenericRecursiveBPlusTree<Day, Integer>: " + payments + " payments in March, " + total[0] + " in total");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveBPlusTree<Integer, String> year = new GenericRecursiveBPlusTree<>(99);
        for (int i = 0; i < n; i++) {
            year.put(i, "p");
        }
        long[] opens = new long[n];
        for (int i = 0; i < n; i++) {
            year.steps().reset();
            year.get(i);
            opens[i] = year.steps().opens();
        }
        out.add("  1,000 payments, up to 99 on a page, finding one: " + Costs.bestAverageWorst(opens) + " pages opened");
        out.add("  get, put and remove: O(log n) in every case, since the entries are always in the lowest row");
        year.steps().reset();
        int read = year.range(400, 599, (key, value) -> { });
        out.add("  reading " + read + " in a row opens " + year.steps().opens() + " pages; finding each one on its own would open " + read * year.height());
        out.add("  a range of m entries: O(log n + m)");
        year.steps().reset();
        year.get(0);
        out.add("  call stack: one call for each row, " + year.steps().maxDepth() + " deep here, so it cannot overflow");
        out.add("  space: O(n) for the entries, and a few signposts more");
        out.add("  already in Java: TreeMap.subMap answers the same question; most databases use B+ trees for it");
        return out.text();
    }
}
