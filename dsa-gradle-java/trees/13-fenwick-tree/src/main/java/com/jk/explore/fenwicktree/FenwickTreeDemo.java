package com.jk.explore.fenwicktree;

/** Follows a step counter: how far have I walked so far, when any day may still change? */
public final class FenwickTreeDemo {

    private static final int DAYS = 365;

    private FenwickTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String entries(FenwickTree walked) {
        StringBuilder out = new StringBuilder();
        for (int i = 1; i <= walked.size(); i++) {
            out.append(i > 1 ? " " : "").append(walked.entry(i));
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("How far so far?");
        out.add("  a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9");
        out.add("  running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44");
        out.add("  but a walk that is added late to day 3 changes six of them");

        out.heading("Totals of a few days each");
        FenwickTree walked = new FenwickTree(8);
        int[] thousands = {4, 7, 3, 6, 5, 8, 2, 9};
        for (int i = 0; i < thousands.length; i++) {
            walked.add(i + 1, thousands[i]);
        }
        out.add("  so let each entry cover only the last few days: " + entries(walked));
        out.add("  entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight");
        out.add("  the rule: the largest power of two that divides the number of the day");

        out.heading("The total up to a day");
        walked.steps().reset();
        out.add("  total(7) = " + walked.total(7) + ", from " + walked.steps().touches() + " entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4");
        out.add("  sum(3, 6) = " + walked.sum(3, 6) + ": the total of day 6 without the total of day 2");

        out.heading("A walk added late");
        walked.steps().reset();
        walked.add(3, 2);
        out.add("  two thousand more on day 3 changes " + walked.steps().touches() + " entries, 3, 4 and 8: " + entries(walked));
        out.add("  total(7) = " + walked.total(7));

        out.heading("When was the goal reached?");
        out.add("  30 thousand steps were reached on day " + walked.dayOfReaching(30) + ": " + walked.total(5) + " after day 5, " + walked.total(6) + " after day 6");

        out.heading("Good days and bad days");
        FenwickTree year = new FenwickTree(DAYS);
        long[] totals = new long[DAYS];
        long[] adds = new long[DAYS];
        long[] running = new long[DAYS];
        for (int day = 1; day <= DAYS; day++) {
            year.steps().reset();
            year.total(day);
            totals[day - 1] = year.steps().touches();
            year.steps().reset();
            year.add(day, 1);
            adds[day - 1] = year.steps().touches();
            running[day - 1] = DAYS - day + 1;
        }
        out.add("  a year of 365 days, asked and changed on each day");
        out.add("  running totals, one change: " + Costs.bestAverageWorst(running) + " numbers changed");
        out.add("  this tree, one change: " + Costs.bestAverageWorst(adds) + " entries changed");
        out.add("  this tree, one total: " + Costs.bestAverageWorst(totals) + " entries read, where running totals read 1");
        out.add("  add and total: best O(1), average and worst O(log n)");
        out.add("  space: O(n), one number for each day, and one more that is not used");
        out.add("  it cannot find the best day of a week: a largest value cannot be taken away again");
        out.add("  already in Java: nothing; Arrays.parallelPrefix only makes plain running totals");
        return out.text();
    }
}
