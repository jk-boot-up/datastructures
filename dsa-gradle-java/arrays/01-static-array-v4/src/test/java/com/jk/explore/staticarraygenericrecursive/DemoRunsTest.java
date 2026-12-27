package com.jk.explore.staticarraygenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveStaticArrayDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void numbersThatHaveLostTheirDays() {
        prints("  temperatures: [21, 23, 19, 25, 24, 22, 20]");
        prints("  days, in a second array: [Mon, Tue, Wed, Thu, Fri, Sat, Sun]");
        prints("  sort or shorten one and forget the other, and every day has the wrong temperature");
        prints("  yet both came from one class: <Integer> in one, <String> in the other");
    }

    @Test
    void oneArrayOfWholeReadings() {
        prints("  [Mon 21 C, Tue 23 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]");
        prints("  get(3) = Thu 25 C: 1 step, day and temperature together");
        prints("  putting a String in this array does not compile, so the mistake never runs");
        prints("  the array holds references: an int is boxed into an Integer object first");
    }

    @Test
    void whichDayWasTheHottest() {
        prints("  findMax() = index 3, Thu 25 C: 6 comparisons, depth 6");
        prints("  \"hottest\" comes from Reading.compareTo, which compares temperatures; the array only calls it");
    }

    @Test
    void whichDayWas24Degrees() {
        prints("  linear search: index 4 after 5 comparisons, depth 5");
        prints("  binary search in the sorted copy [19, 20, 21, 23, 24, 25, 26]: index 4 after 3 comparisons, depth 3");
    }

    @Test
    void aReadingLeftOutAndAReadingThatWasWrong() {
        prints("  insertAt(2): 5 shifts, one call each: [Mon 21 C, Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]");
        prints("  deleteAt(0): 7 shifts, one call each: [Tue 23 C, Wed 18 C, Wed 19 C, Thu 25 C, Fri 24 C, Sat 22 C, Sun 20 C]");
        prints("  reverse(): 3 swaps, from the ends inward: [Sun 20 C, Sat 22 C, Fri 24 C, Thu 25 C, Wed 19 C, Wed 18 C, Tue 23 C]");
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
        prints("  already in Java: ArrayList<E> and Arrays.asList hold any type; a plain T[] is what they are built on");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Numbers that have lost their days",
            "One array of whole readings",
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
