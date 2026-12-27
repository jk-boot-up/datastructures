package com.jk.explore.staticarray;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = StaticArrayDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void theWeekIsFirstWrittenOutByHand() {
        prints("  mon=21 tue=23 wed=19 thu=25 fri=24 sat=22 sun=20");
        prints("  the hottest day, by hand: 6 comparisons written out one by one, answer 25 C");
        prints("  \"day number 3\" needs a switch with 7 branches: 25 C");
    }

    @Test
    void oneArrayReachesAnyReadingInOneStep() {
        prints("  traverse: [21, 23, 19, 25, 24, 22, 20]");
        prints("  capacity 10, n = 7, 40 bytes in one block");
        prints("  the hottest day, by one loop: index 3, 25 C, 6 comparisons");
        prints("  address of arr[3] = base + 3 x 4 = base + 12: computed, not searched");
        prints("  get(3) = 25 C (Thursday): 1 step");
        prints("  update(5, 26) corrects Saturday: 1 step");
    }

    @Test
    void aValueHasToBeSearchedFor() {
        prints("  linearSearch(24): index 4 (Friday) after 5 comparisons");
        prints("  linearSearch(30): -1 after 7 comparisons");
    }

    @Test
    void aSortedCopyIsSearchedByHalves() {
        prints("  sorted copy [19, 20, 21, 23, 24, 25, 26]: binarySearch(24) = index 4 after 3 comparisons");
        prints("  binarySearch on 1,000,000 sorted readings: 20 comparisons");
        prints("  linearSearch on 1,000,000: -1 after 1,000,000 comparisons, with O(1) extra space");
    }

    @Test
    void aMissingReadingNeedsRoom() {
        prints("  insertAt(2, 18): 5 readings shifted right, n = 8");
        prints("  [21, 23, 18, 19, 25, 24, 26, 20]");
    }

    @Test
    void aWrongReadingLeavesAGapToClose() {
        prints("  deleteAt(0) removed 21: 7 readings shifted left, n = 7");
        prints("  [23, 18, 19, 25, 24, 26, 20]");
    }

    @Test
    void aFullArrayRefusesTheNextReading() {
        prints("  27, 28 and 29 added at the end: 0 shifts, n = 10");
        prints("  insertAt(10, 30): overflow: the array is full (10 of 10)");
        prints("  get(10): Index 10 out of bounds for length 10");
    }

    @Test
    void growingCopiesEveryReading() {
        prints("  growing 10 to 31: a new array and 10 copies; capacity 31");
        prints("  insertAt(10, 30) now fits: n = 11");
        prints("  already in Java: int[] itself, and java.util.Arrays for fill, copyOf, sort, binarySearch");
    }

    @Test
    void bestAverageAndWorstCasesAreMeasured() {
        prints("  linear search: best 1, average 4.0, worst 7 comparisons");
        prints("  binary search: best 1, average 2.4, worst 3 comparisons");
        prints("  insert: best 0, average 3.5, worst 7 shifts");
        prints("  delete: best 0, average 3.0, worst 6 shifts");
        prints("  get: best 1, average 1.0, worst 1 step");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A week in seven variables",
            "The same week in one array",
            "Which day was 24 degrees?",
            "Searching a sorted copy",
            "A reading that was left out",
            "A reading that was wrong",
            "No room left",
            "Moving to a bigger array",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
