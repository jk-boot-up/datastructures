package com.jk.explore.sparsetablerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveSparseTableDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void theColdestDayFromHereToThere() {
        prints("  eight days, 0 to 7, and their temperatures in degrees: 5 3 6 1 4 2 7 3");
        prints("  which was the coldest from day 1 to day 6? and from day 4 to day 7? many such questions will come");
        prints("  to read all days of the range each time takes long when the range is long");
    }

    @Test
    void workOutSomeAnswersBefore() {
        prints("  the lowest temperature of each 1, 2, 4 and 8 days in a row:");
        prints("    1 day:  5 3 6 1 4 2 7 3");
        prints("    2 days: 3 3 1 1 2 2 3");
        prints("    4 days: 1 1 1 1 2");
        prints("    8 days: 1");
        prints("  each answer is the lower one of two answers in the row before, so no day is read again");
    }

    @Test
    void twoAnswersAreEnough() {
        prints("  day 1 to day 6 are six days, and there is no row for six, but there is one for four");
        prints("  take the four days from day 1 on, 1 to 4: 1 degrees");
        prints("  and the four days up to day 6, 3 to 6: 1 degrees");
        prints("  so the coldest was day 3, after 2 looks");
        prints("  the days 3 and 4 are in both, and that does no harm: the coldest stays the coldest");
        prints("  for a sum it would be wrong, because these days would count twice");
    }

    @Test
    void aWholeYear() {
        prints("  the coldest of the 91 days from day 90 to day 180: day 93 with 5 degrees, after 2 looks");
        prints("  the coldest of the whole year: day 358 with -8 degrees, after 2 looks again");
        prints("  the table for it has 9 rows, and 2,783 entries");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 ranges of the year, with the table: best 2, average 2.0, worst 2 looks");
        prints("  and to read all days of these ranges: best 1, average 95.2, worst 346 looks");
        prints("  coldestDay: always O(1), however long the range is");
        prints("  to make the table: always O(n log n), and so is its space");
        prints("  call stack: one call for each row and one to stop, 10 deep for a year, so it cannot overflow");
        prints("  the price: when one temperature changes, the table has to be made again");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"The coldest day from here to there",
            "Work out some answers before",
            "Two answers are enough",
            "A whole year",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
