package com.jk.explore.leftistheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveLeftistHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void oneOfTwoHospitalsCloses() {
        prints("  two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes");
        prints("  all its patients move to the other one, and there must be one waiting list");
        prints("  a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions");
    }

    @Test
    void aHeapWithPointers() {
        prints("  North, as (left urgency right): (7 4 (9 5 -))");
        prints("  South: (8 3 6)");
        prints("  nobody is more urgent than the one above, as in every heap");
    }

    @Test
    void oneSideIsAlwaysShort() {
        prints("  the rule: an empty place is never nearer on the left than on the right");
        prints("  so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most");
    }

    @Test
    void theTwoListsAreMerged() {
        prints("  only the two right sides are walked, and the more urgent one goes above: 3 comparisons");
        prints("  (((9 5 6) 4 7) 3 8)");
        prints("  on the way back, where the right side has become the longer one, the two sides change places");
    }

    @Test
    void everythingIsAMerge() {
        prints("  a new patient with a 2 is a heap of one, and is merged: 1 comparison, ((((9 5 6) 4 7) 3 8) 2 -)");
        prints("  2 is called in, and the two parts below are merged: 0 comparisons, (((9 5 6) 4 7) 3 8)");
        prints("  called in one after another: 3, 4, 5, 6, 7, 8, 9");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericRecursiveLeftistHeap<Patient>, merged from two: Cat 2, then Ben 4, then Ann 6");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 patients in a mixed order, each put in: best 0, average 5.1, worst 8 comparisons");
        prints("  two lists of 1,000 merged: 13 comparisons, instead of 1,000 insertions");
        prints("  the 2,000 called in, one after another: best 0, average 10.1, worst 14 comparisons");
        prints("  first: O(1); merge, insert and removeFirst: O(log n) at worst, whatever the order of arrival");
        prints("  call stack: one call for each step along the right sides, 15 deep at most here, so it cannot overflow");
        prints("  space: O(n), two pointers and one number for each patient, where a heap in an array needs neither");
        prints("  already in Java: nothing that can be merged like this");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"One of two hospitals closes",
            "A heap with pointers",
            "One side is always short",
            "The two lists are merged",
            "Everything is a merge",
            "Any element with an order",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
