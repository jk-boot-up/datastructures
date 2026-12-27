package com.jk.explore.staticarrayrecursive;

/** Follows a weather station's week of temperatures: every question is answered by one call for the rest of the list. */
public final class RecursiveStaticArrayDemo {

    static final String[] DAYS = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    static final int[] WEEK = {21, 23, 19, 25, 24, 22, 20};

    private RecursiveStaticArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static RecursiveStaticArray week() {
        RecursiveStaticArray week = RecursiveStaticArray.of(10, WEEK);
        week.steps().reset();
        return week;
    }

    /** Prints how sum(i) unfolds: each call waits for the one below it, down to the base case. */
    static void traceSum(int[] a, int i, String indent, Lines out) {
        if (i == a.length) {
            out.add(indent + "sum(" + i + ") = 0   <- base case: no elements left");
            return;
        }
        out.add(indent + "sum(" + i + ") = " + a[i] + " + sum(" + (i + 1) + ")");
        traceSum(a, i + 1, indent + "  ", out);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("The total, one day at a time");
        out.add("  the sum of the week = the first day + the sum of the rest");
        traceSum(WEEK, 0, "  ", out);
        RecursiveStaticArray a = week();
        long sum = a.sum();
        out.add("  sum() = " + sum + ", with " + a.steps().maxDepth() + " calls waiting on the call stack at the deepest point");

        out.heading("Which day was the hottest?");
        a.steps().reset();
        int max = a.findMax();
        out.add("  findMax() = index " + max + ", " + a.get(max) + " C" + ": " + a.steps().compares() + " comparisons"
                + ", depth " + a.steps().maxDepth());

        out.heading("Which day was 24 degrees?");
        a.steps().reset();
        int at = a.linearSearch(24);
        out.add("  linear search: index " + at + " after " + a.steps().compares() + " comparisons" + ", depth " + a.steps().maxDepth());
        RecursiveStaticArray sorted = RecursiveStaticArray.of(10, 19, 20, 21, 23, 24, 25, 26);
        sorted.steps().reset();
        int found = sorted.binarySearch(24);
        out.add("  binary search in the sorted copy " + sorted + ": index " + found + " after " + sorted.steps().compares()
                + " comparisons" + ", depth " + sorted.steps().maxDepth());

        out.heading("A reading left out, and a reading that was wrong");
        a.steps().reset();
        a.insertAt(2, 18);
        out.add("  insertAt(2): " + a.steps().shifts() + " shifts" + ", one call each" + ": " + a);
        a.steps().reset();
        a.deleteAt(0);
        out.add("  deleteAt(0): " + a.steps().shifts() + " shifts" + ", one call each" + ": " + a);
        a.steps().reset();
        a.reverse();
        out.add("  reverse(): " + a.steps().swaps() + " swaps, from the ends inward: " + a);

        out.heading("No room left");
        while (!a.isFull()) {
            a.insertAt(a.size(), 20);
        }
        try {
            a.insertAt(a.size(), 20);
            throw new AssertionError("a full array took an element");
        } catch (IllegalStateException e) {
            out.add("  insertAt on a full array: " + e.getMessage());
        }

        out.heading("A million readings");
        int million = 1_000_000;
        RecursiveStaticArray big = new RecursiveStaticArray(million);
        for (int i = 0; i < million; i++) {
            big.insertAt(i, i * 2);
        }
        big.steps().reset();
        big.binarySearch(1_333_332);
        out.add("  binary search: " + big.steps().compares() + " comparisons, depth " + big.steps().maxDepth()
                + ": halving keeps the call stack small");
        try {
            big.linearSearch(-1);
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  linear search: StackOverflowError, because every element needs its own waiting call");
        }
        out.add("  a loop does the same search with one variable, so long arrays are walked with loops");

        out.heading("Good days and bad days");
        long[] linear = new long[WEEK.length];
        long[] binary = new long[WEEK.length];
        long[] insert = new long[WEEK.length + 1];
        long[] delete = new long[WEEK.length];
        for (int i = 0; i < WEEK.length; i++) {
            RecursiveStaticArray week = week();
            week.linearSearch(WEEK[i]);
            linear[i] = week.steps().compares();
            week.deleteAt(i);
            delete[i] = week.steps().shifts();
            sorted.steps().reset();
            sorted.binarySearch(sorted.get(i));
            binary[i] = sorted.steps().compares();
        }
        for (int pos = 0; pos <= WEEK.length; pos++) {
            RecursiveStaticArray week = week();
            week.insertAt(pos, 18);
            insert[pos] = week.steps().shifts();
        }
        out.add("  linear search: " + Costs.bestAverageWorst(linear) + " comparisons");
        out.add("  binary search: " + Costs.bestAverageWorst(binary) + " comparisons");
        out.add("  insert: " + Costs.bestAverageWorst(insert) + " shifts");
        out.add("  delete: " + Costs.bestAverageWorst(delete) + " shifts");
        out.add("  get and update: 1 step in every case");
        out.add("  extra space: one call-stack frame for each comparison or shift");
        out.add("  already in Java: int[] itself, and java.util.Arrays, which uses loops");
        return out.text();
    }
}
