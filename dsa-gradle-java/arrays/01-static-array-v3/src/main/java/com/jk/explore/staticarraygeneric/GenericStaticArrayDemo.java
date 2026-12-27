package com.jk.explore.staticarraygeneric;

/** Follows a weather station's week of temperatures: one array type now holds temperatures, names and whole readings. */
public final class GenericStaticArrayDemo {

    static final String[] DAYS = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    static final int[] WEEK = {21, 23, 19, 25, 24, 22, 20};

    private GenericStaticArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The week as readings: each knows its day as well as its temperature. */
    static GenericStaticArray<Reading> week() {
        GenericStaticArray<Reading> week = new GenericStaticArray<>(10);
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
        GenericStaticArray<Integer> temperatures = new GenericStaticArray<>(10);
        GenericStaticArray<String> names = new GenericStaticArray<>(10);
        for (int i = 0; i < WEEK.length; i++) {
            temperatures.insertAt(i, WEEK[i]);
            names.insertAt(i, DAYS[i]);
        }
        out.add("  temperatures: " + temperatures.traverse());
        out.add("  days, in a second array: " + names.traverse());
        out.add("  sort or shorten one and forget the other, and every day has the wrong temperature");
        out.add("  yet both came from one class: <Integer> in one, <String> in the other");

        out.heading("One array of whole readings");
        GenericStaticArray<Reading> a = week();
        out.add("  " + a.traverse());
        a.steps().reset();
        out.add("  get(3) = " + a.get(3) + ": " + a.steps().reads() + " step, day and temperature together");
        out.add("  putting a String in this array does not compile, so the mistake never runs");
        out.add("  the array holds references: an int is boxed into an Integer object first");

        out.heading("Which day was the hottest?");
        a.steps().reset();
        int max = a.findMax();
        out.add("  findMax() = index " + max + ", " + a.get(max) + "" + ": " + a.steps().compares() + " comparisons"
                + " with compareTo");
        out.add("  \"hottest\" comes from Reading.compareTo, which compares temperatures; the array only calls it");

        out.heading("Which day was 24 degrees?");
        a.steps().reset();
        int at = a.linearSearch(new Reading("Fri", 24));
        out.add("  linear search: index " + at + " after " + a.steps().compares() + " comparisons" + " with equals");
        GenericStaticArray<Integer> sorted = new GenericStaticArray<>(10);
        int[] inOrder = {19, 20, 21, 23, 24, 25, 26};
        for (int i = 0; i < inOrder.length; i++) {
            sorted.insertAt(i, inOrder[i]);
        }
        sorted.steps().reset();
        int found = sorted.binarySearch(24);
        out.add("  binary search in the sorted copy " + sorted + ": index " + found + " after " + sorted.steps().compares()
                + " comparisons" + "");

        out.heading("A reading left out, and a reading that was wrong");
        a.steps().reset();
        a.insertAt(2, new Reading("Wed", 18));
        out.add("  insertAt(2): " + a.steps().shifts() + " shifts" + "" + ": " + a);
        a.steps().reset();
        a.deleteAt(0);
        out.add("  deleteAt(0): " + a.steps().shifts() + " shifts" + "" + ": " + a);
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

        out.heading("Good days and bad days");
        long[] linear = new long[WEEK.length];
        long[] binary = new long[WEEK.length];
        long[] insert = new long[WEEK.length + 1];
        long[] delete = new long[WEEK.length];
        for (int i = 0; i < WEEK.length; i++) {
            GenericStaticArray<Reading> week = week();
            week.linearSearch(new Reading(DAYS[i], WEEK[i]));
            linear[i] = week.steps().compares();
            week.deleteAt(i);
            delete[i] = week.steps().shifts();
            sorted.steps().reset();
            sorted.binarySearch(sorted.get(i));
            binary[i] = sorted.steps().compares();
        }
        for (int pos = 0; pos <= WEEK.length; pos++) {
            GenericStaticArray<Reading> week = week();
            week.insertAt(pos, new Reading("new", 18));
            insert[pos] = week.steps().shifts();
        }
        out.add("  linear search: " + Costs.bestAverageWorst(linear) + " comparisons");
        out.add("  binary search: " + Costs.bestAverageWorst(binary) + " comparisons");
        out.add("  insert: " + Costs.bestAverageWorst(insert) + " shifts");
        out.add("  delete: " + Costs.bestAverageWorst(delete) + " shifts");
        out.add("  get and update: 1 step in every case");
        out.add("  extra space: O(1); the array itself is O(capacity)");
        out.add("  already in Java: ArrayList<E> and Arrays.asList hold any type; a plain T[] is what they are built on");
        return out.text();
    }
}
