package com.jk.explore.sparsetable;

/**
 * The coldest day in any range of days, always after two looks.
 *
 * <p>The answers for all ranges of 1, 2, 4, 8, ... days are worked out before, each from two answers for half as many
 * days. Any other range is covered by two of these ranges. They may overlap, for a day that is looked at twice is still
 * the coldest one. The temperatures must not change after that.
 */
public final class SparseTable {

    private final int[] temperatures;
    private final int[][] coldest;          // coldest[k][i]: the coldest of the 2 to the power of k days from i on
    private final StepCounter steps = new StepCounter();

    /** Works out all rows. O(n log n) for n days. */
    public SparseTable(int... temperatures) {
        this.temperatures = new int[temperatures.length];
        for (int day = 0; day < temperatures.length; day++) {
            this.temperatures[day] = temperatures[day];
        }
        coldest = new int[power(temperatures.length) + 1][];
        coldest[0] = new int[temperatures.length];
        for (int day = 0; day < temperatures.length; day++) {
            coldest[0][day] = day;                              // one day alone is the coldest of itself
        }
        for (int k = 1; k < coldest.length; k++) {
            int half = 1 << k - 1;
            coldest[k] = new int[temperatures.length - 2 * half + 1];
            for (int day = 0; day < coldest[k].length; day++) {
                coldest[k][day] = colder(coldest[k - 1][day], coldest[k - 1][day + half]);
            }
        }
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

    /** How often a number can be halved until 1 is left: 0 for 1, 1 for 2 and 3, 2 for 4 to 7, and so on. */
    private static int power(int number) {
        int power = 0;
        for (; number > 1; number /= 2) {
            power++;
        }
        return power;
    }
}
