package com.jk.explore.segmenttreerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveSegmentTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void rainBetweenAnyTwoDays() {
        prints("  a weather station writes down the rain of each day, in millimetres: 3 0 5 2 8 1 0 4");
        prints("  how much fell from day 1 to day 6, counting from 0? adding up six numbers is easy");
        prints("  for a whole year, and thousands of such questions, it is a lot of adding");
        prints("  running totals answer at once, but one corrected day changes every total after it");
    }

    @Test
    void sumsOfPairsAndPairsOfThose() {
        prints("  the days:         3 0 5 2 8 1 0 4");
        prints("  two days each:    3 7 9 4");
        prints("  four days each:   10 13");
        prints("  all eight:        23");
    }

    @Test
    void aFewReadySumsMakeTheAnswer() {
        prints("  sum(1, 6) = 16, from 4 sums: day 1, days 2 and 3, days 4 and 5, day 6");
        prints("  sum(4, 7) = 13, from 1: the second half is ready");
    }

    @Test
    void aCorrection() {
        prints("  day 2 was 7, not 5, so one number changes in each row");
        prints("  the days:         3 0 7 2 8 1 0 4");
        prints("  two days each:    3 9 9 4");
        prints("  four days each:   12 13");
        prints("  all eight:        25");
        prints("  sum(1, 6) = 18");
    }

    @Test
    void theWettestDay() {
        prints("  keep the largest of each pair as well, and the same steps find it");
        prints("  largest(0, 3) = 7, largest(0, 7) = 8");
        prints("  running totals cannot do this: a largest value cannot be taken away again");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  all 66,795 questions about a year of 365 days");
        prints("  adding up the days: best 1, average 122.3, worst 365 numbers added");
        prints("  with the tree: best 1, average 6.4, worst 14 numbers added");
        prints("  sum and largest: best O(1), average and worst O(log n)");
        prints("  set: always O(log n), one number in each of the 10 rows; building: O(n)");
        prints("  call stack: one call for each row, 10 deep for a year");
        prints("  space: O(n), here 1,024 sums for 365 days, since the lowest row has 512 places");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Rain between any two days",
            "Sums of pairs, and pairs of those",
            "A few ready sums make the answer",
            "A correction",
            "The wettest day",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
