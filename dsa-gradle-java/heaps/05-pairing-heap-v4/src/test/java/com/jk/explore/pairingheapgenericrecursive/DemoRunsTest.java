package com.jk.explore.pairingheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursivePairingHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aHelpDeskOnABusyDay() {
        prints("  each request has some minutes left until it must be answered, and the one with the fewest is next");
        prints("  requests pour in all the time, so taking one in must be quick");
        prints("  the idea: do as little as possible now, and tidy up only when a request is answered");
    }

    @Test
    void aNewRequestIsOneComparison() {
        prints("  requests with 5 and 8 minutes, as top(those below): 5(8)");
        prints("  one with 3 minutes comes in, is compared with the top, and goes above it: 3(5(8))");
        prints("  9, 6 and 7 come in, and each is hung below the 3: 3(7 6 9 5(8))");
    }

    @Test
    void twoDesksBecomeOne() {
        prints("  the other desk: 4(10)");
        prints("  the two tops are compared, and that is all: 1 comparison");
        prints("  3(4(10) 7 6 9 5(8))");
    }

    @Test
    void theFirstOneLeavesARow() {
        prints("  3 is answered, and 4, 7, 6, 9 and 5 are left in a row");
        prints("  first in pairs: 4 with 7, 6 with 9, and 5 stays alone");
        prints("  then from the last pair to the first: 5 with 6, and 4 with 5");
        prints("  4 comparisons, and the row is short again: 4(5(6(9) 8) 7 10)");
    }

    @Test
    void answeredOneAfterAnother() {
        prints("  4, 5, 6, 7, 8, 9, 10");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericRecursivePairingHeap<Request>: Ben 5, then Cat 10, then Ann 20");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  call stack: one call for each pair, so 339 deep for the first of 1,000");
        prints("  1,000 requests come in, in a mixed order: 1 comparison each, and none for the first");
        prints("  the first answer after that tidies up everything: 678 comparisons");
        prints("  all 1,000 answers: best 0, average 11.0, worst 678 comparisons");
        prints("  first, insert and merge: O(1), always");
        prints("  removeFirst: average O(log n) over many answers, worst O(n) for a single one");
        prints("  a row of 1,000,000 ends in a StackOverflowError");
        prints("  space: O(n), two pointers for each request");
        prints("  already in Java: nothing that can be merged like this");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A help desk on a busy day",
            "A new request is one comparison",
            "Two desks become one",
            "The first one leaves a row",
            "Answered one after another",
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
