package com.jk.explore.staticarrayrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveStaticArrayDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void theTotalOneDayAtATime() {
        prints("  the sum of the week = the first day + the sum of the rest");
        prints("  sum(0) = 21 + sum(1)");
        prints("    sum(1) = 23 + sum(2)");
        prints("      sum(2) = 19 + sum(3)");
        prints("        sum(3) = 25 + sum(4)");
        prints("          sum(4) = 24 + sum(5)");
        prints("            sum(5) = 22 + sum(6)");
        prints("              sum(6) = 20 + sum(7)");
        prints("                sum(7) = 0   <- base case: no elements left");
        prints("  sum() = 154, with 7 calls waiting on the call stack at the deepest point");
    }

    @Test
    void whichDayWasTheHottest() {
        prints("  findMax() = index 3, 25 C: 6 comparisons, depth 6");
    }

    @Test
    void whichDayWas24Degrees() {
        prints("  linear search: index 4 after 5 comparisons, depth 5");
        prints("  binary search in the sorted copy [19, 20, 21, 22, 23, 24, 25]: index 5 after 2 comparisons, depth 2");
    }

    @Test
    void aReadingLeftOutAndAReadingThatWasWrong() {
        prints("  insertAt(2): 5 shifts, one call each: [21, 23, 18, 19, 25, 24, 22, 20]");
        prints("  deleteAt(0): 7 shifts, one call each: [23, 18, 19, 25, 24, 22, 20]");
        prints("  reverse(): 3 swaps, from the ends inward: [20, 22, 24, 25, 19, 18, 23]");
    }

    @Test
    void noRoomLeft() {
        prints("  insertAt on a full array: overflow: the array is full (10 of 10)");
    }

    @Test
    void aMillionReadings() {
        prints("  binary search: 20 comparisons, depth 20: halving keeps the call stack small");
        prints("  linear search: StackOverflowError, because every element needs its own waiting call");
        prints("  a loop does the same search with one variable, so long arrays are walked with loops");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  linear search: best 1, average 4.0, worst 7 comparisons");
        prints("  binary search: best 1, average 2.4, worst 3 comparisons");
        prints("  insert: best 0, average 3.5, worst 7 shifts");
        prints("  delete: best 0, average 3.0, worst 6 shifts");
        prints("  get and update: 1 step in every case");
        prints("  extra space: one call-stack frame for each comparison or shift");
        prints("  already in Java: int[] itself, and java.util.Arrays, which uses loops");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"The total, one day at a time",
            "Which day was the hottest?",
            "Which day was 24 degrees?",
            "A reading left out, and a reading that was wrong",
            "No room left",
            "A million readings",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
