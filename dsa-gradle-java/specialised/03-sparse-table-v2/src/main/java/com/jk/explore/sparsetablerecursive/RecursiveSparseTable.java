package com.jk.explore.sparsetablerecursive;

/**
 * The coldest day in any range of days, always after two looks.
 *
 * <p>The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many
 * days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still
 * the coldest one. The temperatures must not change after that.
 *
 * <p>The table is filled recursively, and each call makes one row out of the row before.
 */
public final class RecursiveSparseTable {

    private final int[] temperatures;
    private final int[][] coldest;          // coldest[k][i]: the coldest of the 2 to the power of k days from i on
    private final StepCounter steps = new StepCounter();

    /** Works out all rows. O(n log n) for n days. */
    public RecursiveSparseTable(int... temperatures) {
        this.temperatures = new int[temperatures.length];
        for (int day = 0; day < temperatures.length; day++) {
            this.temperatures[day] = temperatures[day];
        }
        coldest = new int[power(temperatures.length) + 1][];
        fill(0);
    }

    public int days() {
        return temperatures.length;
    }

    public int temperature(int day) {
        return temperatures[day];
    }

    public int rows() {
        return coldest.length;
    }

    /** How many ranges a row has an answer for. */
    public int ranges(int row) {
        return coldest[row].length;
    }

    /** The coldest day of a range of the table: 2 to the power of row days, from a day on. */
    public int answer(int row, int from) {
        return coldest[row][from];
    }

    public StepCounter steps() {
        return steps;
    }

    /** The coldest day from one day to another, both included; the first one if there are several. Always O(1). */
    public int coldestDay(int from, int to) {
        if (from < 0 || to < from || to >= temperatures.length) {
            throw new IndexOutOfBoundsException("days " + from + " to " + to + " of " + temperatures.length);
        }
        int[] row = coldest[power(to - from + 1)];
        int width = temperatures.length - row.length + 1;       // how many days each range of this row has
        steps.look();
        steps.look();
        return colder(row[from], row[to - width + 1]);          // from the first day on, and up to the last day
    }

    private int colder(int day, int later) {
        return temperatures[later] < temperatures[day] ? later : day;
    }

    /** Makes one row, and leaves the rows after it to the next call. */
    private void fill(int k) {
        steps.enter();
        if (k < coldest.length) {
            coldest[k] = new int[temperatures.length - (1 << k) + 1];
            for (int day = 0; day < coldest[k].length; day++) {
                coldest[k][day] = k == 0 ? day : colder(coldest[k - 1][day], coldest[k - 1][day + (1 << k - 1)]);
            }
            fill(k + 1);
        }
        steps.exit();
    }

    /** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
    private static int power(int number) {
        return number < 2 ? 0 : 1 + power(number / 2);
    }
}
