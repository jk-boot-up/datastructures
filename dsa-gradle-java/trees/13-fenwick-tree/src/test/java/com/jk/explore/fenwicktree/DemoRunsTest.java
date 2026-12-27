package com.jk.explore.fenwicktree;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = FenwickTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void howFarSoFar() {
        prints("  a watch counts steps, in thousands, on each of eight days: 4 7 3 6 5 8 2 9");
        prints("  running totals say at once how far it was up to any day: 4 11 14 20 25 33 35 44");
        prints("  but a walk that is added late to day 3 changes six of them");
    }

    @Test
    void totalsOfAFewDaysEach() {
        prints("  so let each entry cover only the last few days: 4 11 3 20 5 13 2 44");
        prints("  entries 1, 3, 5 and 7 cover one day, 2 and 6 cover two, 4 covers four, and 8 all eight");
        prints("  the rule: the largest power of two that divides the number of the day");
    }

    @Test
    void theTotalUpToADay() {
        prints("  total(7) = 35, from 3 entries: 7 covers day 7, 6 covers days 5 and 6, 4 covers days 1 to 4");
        prints("  sum(3, 6) = 22: the total of day 6 without the total of day 2");
    }

    @Test
    void aWalkAddedLate() {
        prints("  two thousand more on day 3 changes 3 entries, 3, 4 and 8: 4 11 5 22 5 13 2 46");
        prints("  total(7) = 37");
    }

    @Test
    void whenWasTheGoalReached() {
        prints("  30 thousand steps were reached on day 6: 27 after day 5, 35 after day 6");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a year of 365 days, asked and changed on each day");
        prints("  running totals, one change: best 1, average 183.0, worst 365 numbers changed");
        prints("  this tree, one change: best 1, average 4.6, worst 9 entries changed");
        prints("  this tree, one total: best 1, average 4.1, worst 8 entries read, where running totals read 1");
        prints("  add and total: best O(1), average and worst O(log n)");
        prints("  space: O(n), one number for each day, and one more that is not used");
        prints("  it cannot find the best day of a week: a largest value cannot be taken away again");
        prints("  already in Java: nothing; Arrays.parallelPrefix only makes plain running totals");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"How far so far?",
            "Totals of a few days each",
            "The total up to a day",
            "A walk added late",
            "When was the goal reached?",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
