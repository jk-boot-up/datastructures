package com.jk.explore.sparsetablerecursive;

/** Follows somebody who has written down the temperature of every day of a year. */
public final class RecursiveSparseTableDemo {

    private RecursiveSparseTableDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The temperatures of a year in degrees: cold, warm in the middle, cold again, and each day a little by chance. */
    private static int[] year() {
        int[] order = Mixed.order(365);
        int[] year = new int[365];
        for (int day = 0; day < 365; day++) {
            year[day] = (182 - Math.abs(182 - day)) * 25 / 182 - 8 + order[day] % 10;
        }
        return year;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("The coldest day from here to there");
        RecursiveSparseTable week = new RecursiveSparseTable(5, 3, 6, 1, 4, 2, 7, 3);
        out.add("  eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3");
        out.add("  which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come");
        out.add("  to read all days of the range each time takes long when the range is long");

        out.heading("Work out some answers before");
        out.add("  the lowest temperature of each 1, 2, 4 and 8 days in a row:");
        for (int row = 0; row < week.rows(); row++) {
            StringBuilder line = new StringBuilder();
            for (int day = 0; day < week.ranges(row); day++) {
                line.append(' ').append(week.temperature(week.answer(row, day)));
            }
            out.add("    " + (1 << row) + (row == 0 ? " day: " : " days:") + line);
        }
        out.add("  each answer is the lower one of two answers in the row before, so no day is read again");

        out.heading("Two answers are enough");
        week.steps().reset();
        int day = week.coldestDay(1, 6);
        out.add("  day 1 to day 6 are six days, and there is no row for six, but there is one for four");
        out.add("  take the four days from day 1 on, 1 to 4: " + week.temperature(week.answer(2, 1)) + " degrees");
        out.add("  and the four days up to day 6, 3 to 6: " + week.temperature(week.answer(2, 3)) + " degrees");
        out.add("  so the coldest was day " + day + ", after " + week.steps().looks() + " looks");
        out.add("  the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest");
        out.add("  for a sum it would be wrong, because these days would count twice");

        out.heading("A whole year");
        RecursiveSparseTable year = new RecursiveSparseTable(year());
        year.steps().reset();
        day = year.coldestDay(90, 180);
        out.add("  the coldest of the 91 days from day 90 to day 180: day " + day + " with " + year.temperature(day) + " degrees, after "
                + year.steps().looks() + " looks");
        day = year.coldestDay(0, 364);
        out.add("  the coldest of the whole year: day " + day + " with " + year.temperature(day) + " degrees, after 2 looks again");
        int entries = 0;
        for (int row = 0; row < year.rows(); row++) {
            entries += year.ranges(row);
        }
        out.add("  the table for it has " + year.rows() + " rows, and " + Costs.number(entries) + " entries");

        out.heading("Good days and bad days");
        int[] order = Mixed.order(1000);
        long[] looks = new long[1000];
        long[] days = new long[1000];
        for (int i = 0; i < 1000; i++) {
            int from = order[i] % 365;
            int to = from + order[(i + 500) % 1000] % (365 - from);
            year.steps().reset();
            year.coldestDay(from, to);
            looks[i] = year.steps().looks();
            days[i] = to - from + 1;
        }
        out.add("  1,000 ranges of the year, with the table: " + Costs.bestAverageWorst(looks) + " looks");
        out.add("  and to read all days of these ranges: " + Costs.bestAverageWorst(days) + " looks");
        out.add("  coldestDay: always O(1), however long the range is");
        out.add("  to make the table: always O(n log n), and so is its space");
        out.add("  call stack: one call for each row and one to stop, " + new RecursiveSparseTable(year()).steps().maxDepth() + " deep for a year, so it cannot overflow");
        out.add("  the price: when one temperature changes, the table has to be made again");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
