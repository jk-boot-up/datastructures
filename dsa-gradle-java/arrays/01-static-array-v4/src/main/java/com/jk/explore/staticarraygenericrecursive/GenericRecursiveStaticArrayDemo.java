package com.jk.explore.staticarraygenericrecursive;

/** Follows a weather station's week of temperatures: every question is answered by one call for the rest of the list. */
public final class GenericRecursiveStaticArrayDemo {

    static final String[] DAYS = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    static final int[] WEEK = {21, 23, 19, 25, 24, 22, 20};

    private GenericRecursiveStaticArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The week as readings: each knows its day as well as its temperature. */
    static GenericRecursiveStaticArray<Reading> week() {
        GenericRecursiveStaticArray<Reading> week = new GenericRecursiveStaticArray<>(10);
        for (int i = 0; i < WEEK.length; i++) {
            week.insertAt(i, new Reading(DAYS[i], WEEK[i]));
        }
        week.steps().reset();
        return week;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Numbers that have lost their days");
        GenericRecursiveStaticArray<Integer> temperatures = new GenericRecursiveStaticArray<>(10);
        GenericRecursiveStaticArray<String> names = new GenericRecursiveStaticArray<>(10);
        for (int i = 0; i < WEEK.length; i++) {
            temperatures.insertAt(i, WEEK[i]);
            names.insertAt(i, DAYS[i]);
        }
        out.add("  temperatures: " + temperatures.traverse());
        out.add("  days, in a second array: " + names.traverse());
        out.add("  sort or shorten one and forget the other, and every day has the wrong temperature");
        out.add("  yet both came from one class: <Integer> in one, <String> in the other");

        out.heading("One array of whole readings");
        GenericRecursiveStaticArray<Reading> a = week();
        out.add("  " + a.traverse());
        a.steps().reset();
        out.add("  get(3) = " + a.get(3) + ": " + a.steps().reads() + " step, day and temperature together");
        out.add("  putting a String in this array does not compile, so the mistake never runs");
        out.add("  the array holds references: an int is boxed into an Integer object first");

        out.heading("Which day was the hottest?");
        a.steps().reset();
        int max = a.findMax();
        out.add("  findMax() = index " + max + ", " + a.get(max) + "" + ": " + a.steps().compares() + " comparisons"
                + ", depth " + a.steps().maxDepth());
        out.add("  \"hottest\" comes from Reading.compareTo, which compares temperatures; the array only calls it");

        out.heading("Which day was 24 degrees?");
        a.steps().reset();
        int at = a.linearSearch(new Reading("Fri", 24));
        out.add("  linear search: index " + at + " after " + a.steps().compares() + " comparisons" + ", depth " + a.steps().maxDepth());
        GenericRecursiveStaticArray<Integer> sorted = new GenericRecursiveStaticArray<>(10);
        int[] inOrder = {19, 20, 21, 22, 23, 24, 25};
        for (int i = 0; i < inOrder.length; i++) {
            sorted.insertAt(i, inOrder[i]);
        }
        sorted.steps().reset();
        int found = sorted.binarySearch(24);
        out.add("  binary search in the sorted copy " + sorted + ": index " + found + " after " + sorted.steps().compares()
                + " comparisons" + ", depth " + sorted.steps().maxDepth());

        out.heading("A reading left out, and a reading that was wrong");
        a.steps().reset();
        a.insertAt(2, new Reading("Wed", 18));
        out.add("  insertAt(2): " + a.steps().shifts() + " shifts" + ", one call each" + ": " + a);
        a.steps().reset();
        a.deleteAt(0);
        out.add("  deleteAt(0): " + a.steps().shifts() + " shifts" + ", one call each" + ": " + a);
        a.steps().reset();
        a.reverse();
        out.add("  reverse(): " + a.steps().swaps() + " swaps, from the ends inward: " + a);

        out.heading("No room left");
        while (!a.isFull()) {
            a.insertAt(a.size(), new Reading("new", 20));
        }
        try {
            a.insertAt(a.size(), new Reading("new", 20));
            throw new AssertionError("a full array took an element");
        } catch (IllegalStateException e) {
            out.add("  insertAt on a full array: " + e.getMessage());
        }

        out.heading("A million readings");
        int million = 1_000_000;
        GenericRecursiveStaticArray<Integer> big = new GenericRecursiveStaticArray<>(million);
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
            GenericRecursiveStaticArray<Reading> week = week();
            week.linearSearch(new Reading(DAYS[i], WEEK[i]));
            linear[i] = week.steps().compares();
            week.deleteAt(i);
            delete[i] = week.steps().shifts();
            sorted.steps().reset();
            sorted.binarySearch(sorted.get(i));
            binary[i] = sorted.steps().compares();
        }
        for (int pos = 0; pos <= WEEK.length; pos++) {
            GenericRecursiveStaticArray<Reading> week = week();
            week.insertAt(pos, new Reading("new", 18));
            insert[pos] = week.steps().shifts();
        }
        out.add("  linear search: " + Costs.bestAverageWorst(linear) + " comparisons");
        out.add("  binary search: " + Costs.bestAverageWorst(binary) + " comparisons");
        out.add("  insert: " + Costs.bestAverageWorst(insert) + " shifts");
        out.add("  delete: " + Costs.bestAverageWorst(delete) + " shifts");
        out.add("  get and update: 1 step in every case");
        out.add("  extra space: one call-stack frame for each comparison or shift");
        out.add("  already in Java: ArrayList<E> and Arrays.asList hold any type; a plain T[] is what they are built on");
        return out.text();
    }
}
