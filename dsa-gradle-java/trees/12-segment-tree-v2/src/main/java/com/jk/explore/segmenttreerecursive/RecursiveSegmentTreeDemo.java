package com.jk.explore.segmenttreerecursive;

/** Follows a weather station: how much rain fell between any two days, when old numbers may be corrected. */
public final class RecursiveSegmentTreeDemo {

    private static final int DAYS = 365;

    private RecursiveSegmentTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** One row of the tree, from its first node. */
    private static String row(RecursiveSegmentTree rain, int first) {
        StringBuilder out = new StringBuilder();
        for (int node = first; node < 2 * first; node++) {
            out.append(node > first ? " " : "").append(rain.sumAt(node));
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Rain between any two days");
        out.add("  a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4");
        out.add("  how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy");
        out.add("  for a whole year, and thousands of such questions, it is a lot of adding");
        out.add("  running totals answer at once, but one corrected day changes every total after it");

        out.heading("Sums of pairs, and pairs of those");
        RecursiveSegmentTree rain = new RecursiveSegmentTree(new int[] {3, 0, 5, 2, 8, 1, 0, 4});
        out.add("  the days:         " + row(rain, 8));
        out.add("  two days each:    " + row(rain, 4));
        out.add("  four days each:   " + row(rain, 2));
        out.add("  all eight:        " + row(rain, 1));

        out.heading("A few ready sums make the answer");
        rain.steps().reset();
        out.add("  sum(1, 6) = " + rain.sum(1, 6) + ", from " + rain.steps().touches() + " sums: day 1, days 2 and 3, days 4 and 5, day 6");
        rain.steps().reset();
        out.add("  sum(4, 7) = " + rain.sum(4, 7) + ", from " + rain.steps().touches() + ": the second half is ready");

        out.heading("A correction");
        rain.set(2, 7);
        out.add("  day 2 was 7, not 5, so one number changes in each row");
        out.add("  the days:         " + row(rain, 8));
        out.add("  two days each:    " + row(rain, 4));
        out.add("  four days each:   " + row(rain, 2));
        out.add("  all eight:        " + row(rain, 1));
        out.add("  sum(1, 6) = " + rain.sum(1, 6));

        out.heading("The wettest day");
        out.add("  keep the largest of each pair as well, and the same steps find it");
        out.add("  largest(0, 3) = " + rain.largest(0, 3) + ", largest(0, 7) = " + rain.largest(0, 7));
        out.add("  running totals cannot do this: a largest value cannot be taken away again");

        out.heading("Good days and bad days");
        int[] year = new int[DAYS];
        for (int i = 0; i < DAYS; i++) {
            year[i] = i % 10;
        }
        RecursiveSegmentTree tree = new RecursiveSegmentTree(year);
        long[] plain = new long[DAYS * (DAYS + 1) / 2];
        long[] costs = new long[plain.length];
        int n = 0;
        for (int from = 0; from < DAYS; from++) {
            for (int to = from; to < DAYS; to++) {
                tree.steps().reset();
                tree.sum(from, to);
                plain[n] = to - from + 1;
                costs[n++] = tree.steps().touches();
            }
        }
        out.add("  all " + Costs.number(n) + " questions about a year of 365 days");
        out.add("  adding up the days: " + Costs.bestAverageWorst(plain) + " numbers added");
        out.add("  with the tree: " + Costs.bestAverageWorst(costs) + " numbers added");
        out.add("  sum and largest: best O(1), average and worst O(log n)");
        int rows = 0;
        for (int node = tree.leaves(); node >= 1; node /= 2) {
            rows++;
        }
        out.add("  set: always O(log n), one number in each of the " + rows + " rows; building: O(n)");
        tree.steps().reset();
        tree.sum(1, DAYS - 2);
        out.add("  call stack: one call for each row, " + tree.steps().maxDepth() + " deep for a year");
        out.add("  space: O(n), here " + Costs.number(2 * tree.leaves()) + " sums for 365 days, since the lowest row has " + tree.leaves() + " places");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
