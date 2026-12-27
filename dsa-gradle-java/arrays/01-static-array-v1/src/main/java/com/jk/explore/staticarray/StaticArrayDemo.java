package com.jk.explore.staticarray;

import java.util.Locale;

/**
 * Follows a weather station's list of temperatures from start to finish, printing the real step counts.
 *
 * <p>The worked example is a week of daily temperatures in degrees Celsius, Monday at index 0
 * through Sunday at index 6, in an array of capacity 10. Each thing the station needs next leads to
 * the next operation, on the same array.
 */
public final class StaticArrayDemo {

    static final String[] DAYS = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    static final int[] WEEK = {21, 23, 19, 25, 24, 22, 20};
    static final int CAPACITY = 10;

    private StaticArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.add("A week in seven variables");
        WeekInVariables byHand = new WeekInVariables(21, 23, 19, 25, 24, 22, 20);
        out.add("  mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20");
        out.add("  the hottest day, by hand: " + WeekInVariables.HAND_WRITTEN_COMPARISONS
                + " comparisons written out one by one, answer " + byHand.hottest() + " C");
        out.add("  \"day number 3\" needs a switch with 7 branches: " + byHand.day(3) + " C");

        out.add("");
        out.add("The same week in one array");
        StaticArray a = StaticArray.of(CAPACITY, WEEK);
        out.add("  traverse: " + a.traverse());
        out.add("  capacity " + a.capacity() + ", n = " + a.size() + ", " + a.bytes() + " bytes in one block");
        a.steps().reset();
        int hottest = a.findMax();
        out.add("  the hottest day, by one loop: index " + hottest + ", " + a.get(hottest) + " C, "
                + a.steps().compares() + " comparisons");
        out.add("  address of arr[3] = base + 3 x " + StaticArray.ELEMENT_BYTES + " = base + "
                + 3 * StaticArray.ELEMENT_BYTES + ": computed, not searched");
        a.steps().reset();
        out.add("  get(3) = " + a.get(3) + " C (" + DAYS[3] + "): " + a.steps().reads() + " step");
        a.steps().reset();
        a.update(5, 26);
        out.add("  update(5, 26) corrects " + DAYS[5] + ": " + a.steps().writes() + " step");

        out.add("");
        out.add("Which day was 24 degrees?");
        a.steps().reset();
        int at = a.linearSearch(24);
        out.add("  linearSearch(24): index " + at + " (" + DAYS[at] + ") after " + a.steps().compares()
                + " comparisons");
        a.steps().reset();
        int miss = a.linearSearch(30);
        out.add("  linearSearch(30): " + miss + " after " + a.steps().compares() + " comparisons");

        out.add("");
        out.add("Searching a sorted copy");
        StaticArray sorted = StaticArray.of(CAPACITY, 19, 20, 21, 23, 24, 25, 26);
        int found = sorted.binarySearch(24);
        out.add("  sorted copy " + sorted + ": binarySearch(24) = index " + found + " after "
                + sorted.steps().compares() + " comparisons");
        int million = 1_000_000;
        int[] values = new int[million];
        for (int i = 0; i < million; i++) {
            values[i] = i * 2;
        }
        StaticArray big = StaticArray.of(million, values);
        big.binarySearch(1_333_332);
        out.add("  binarySearch on 1,000,000 sorted readings: " + big.steps().compares() + " comparisons");
        big.steps().reset();
        out.add("  linearSearch on 1,000,000: " + big.linearSearch(-1) + " after "
                + String.format(Locale.ROOT, "%,d", big.steps().compares()) + " comparisons, with O(1) extra space");

        out.add("");
        out.add("A reading that was left out");
        a.steps().reset();
        a.insertAt(2, 18);
        out.add("  insertAt(2, 18): " + a.steps().shifts() + " readings shifted right, n = " + a.size());
        out.add("  " + a);

        out.add("");
        out.add("A reading that was wrong");
        a.steps().reset();
        int gone = a.deleteAt(0);
        out.add("  deleteAt(0) removed " + gone + ": " + a.steps().shifts() + " readings shifted left, n = " + a.size());
        out.add("  " + a);

        out.add("");
        out.add("No room left");
        a.steps().reset();
        a.insertAt(a.size(), 27);
        a.insertAt(a.size(), 28);
        a.insertAt(a.size(), 29);
        out.add("  27, 28 and 29 added at the end: " + a.steps().shifts() + " shifts, n = " + a.size());
        try {
            a.insertAt(a.size(), 30);
            out.add("  one more insert fits");
        } catch (IllegalStateException e) {
            out.add("  insertAt(10, 30): " + e.getMessage());
        }
        try {
            a.get(a.size());
            out.add("  get(" + a.size() + ") works");
        } catch (IndexOutOfBoundsException e) {
            out.add("  get(" + a.size() + "): " + e.getMessage());
        }

        out.add("");
        out.add("Moving to a bigger array");
        a.steps().reset();
        StaticArray month = a.copyWithCapacity(31);
        out.add("  growing " + a.capacity() + " to 31: a new array and " + a.steps().copies()
                + " copies; capacity " + month.capacity());
        month.insertAt(month.size(), 30);
        out.add("  insertAt(10, 30) now fits: n = " + month.size());
        out.add("  already in Java: int[] itself, and java.util.Arrays for fill, copyOf, sort, binarySearch");

        out.add("");
        out.add("Good days and bad days");
        int last = WEEK.length - 1;
        long[] linear = new long[WEEK.length];
        long[] binary = new long[WEEK.length];
        long[] insert = new long[WEEK.length + 1];
        long[] delete = new long[WEEK.length];
        long[] access = new long[WEEK.length];
        for (int i = 0; i <= last; i++) {
            StaticArray week = StaticArray.of(CAPACITY, WEEK);
            week.linearSearch(WEEK[i]);
            linear[i] = week.steps().compares();
            week.get(i);
            access[i] = week.steps().reads();
            week.deleteAt(i);
            delete[i] = week.steps().shifts();
            StaticArray inOrder = StaticArray.of(CAPACITY, 19, 20, 21, 23, 24, 25, 26);
            inOrder.binarySearch(inOrder.get(i));
            binary[i] = inOrder.steps().compares();
        }
        for (int pos = 0; pos <= WEEK.length; pos++) {
            StaticArray week = StaticArray.of(CAPACITY, WEEK);
            week.insertAt(pos, 18);
            insert[pos] = week.steps().shifts();
        }
        out.add("  linear search: " + bestAverageWorst(linear) + " comparisons");
        out.add("  binary search: " + bestAverageWorst(binary) + " comparisons");
        out.add("  insert: " + bestAverageWorst(insert) + " shifts");
        out.add("  delete: " + bestAverageWorst(delete) + " shifts");
        out.add("  get: " + bestAverageWorst(access) + " step");
        return out.text();
    }

    /** The smallest, the mean and the largest of the measured costs. */
    static String bestAverageWorst(long[] costs) {
        long best = costs[0];
        long worst = costs[0];
        long total = 0;
        for (int i = 0; i < costs.length; i++) {
            if (costs[i] < best) {
                best = costs[i];
            }
            if (costs[i] > worst) {
                worst = costs[i];
            }
            total += costs[i];
        }
        return "best " + best + ", average " + String.format(Locale.ROOT, "%.1f", (double) total / costs.length)
                + ", worst " + worst;
    }
}
