package com.jk.explore.daryheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveDAryHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aLongWayUp() {
        prints("  in a binary heap two patients are below each one, so a million patients make 20 rows");
        prints("  somebody very urgent, who comes in at the end, has to climb them all");
    }

    @Test
    void fourBelowEachInsteadOfTwo() {
        prints("  nobody is more urgent than the one above, as before, but now four are below each");
        prints("  5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: 2 / 3 8 6 4 / 7 9 5 6");
        prints("  a million patients make 11 rows");
        prints("  above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4");
    }

    @Test
    void somebodyVeryUrgent() {
        prints("  a 1 comes in at the end and climbs: 2 moves, 2 comparisons");
        prints("  1 / 3 2 6 4 / 7 9 5 6 8");
        prints("  only the one above is asked, so more ways down make climbing cheaper");
    }

    @Test
    void theFirstIsCalledIn() {
        prints("  1 leaves, and the last one takes the empty place and sinks");
        prints("  in each row, the most urgent of the four below has to be found first: 1 move, 4 comparisons");
        prints("  2 / 3 8 6 4 / 7 9 5 6");
    }

    @Test
    void howManyWaysAreBest() {
        prints("  1,000 patients in a mixed order:");
        prints("  2 ways down: 10 rows, 2,234 comparisons to put all in, 14,952 to call all in");
        prints("  3 ways down: 7 rows, 1,711 comparisons to put all in, 14,931 to call all in");
        prints("  4 ways down: 6 rows, 1,537 comparisons to put all in, 16,312 to call all in");
        prints("  8 ways down: 5 rows, 1,304 comparisons to put all in, 22,789 to call all in");
        prints("  16 ways down: 4 rows, 1,184 comparisons to put all in, 36,394 to call all in");
        prints("  many more come in than are called: take more ways; as many: three or four are a good choice");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericRecursiveDAryHeap<Patient>, ordered by urgency: Ben 2, then Cat 4, then Ann 6");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  four ways, 1,000 patients in a mixed order, each put in: best 0, average 0.5, worst 4 moves");
        prints("  and each called in: best 0, average 4.0, worst 5 moves");
        prints("  first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst");
        prints("  removeFirst: O(d x log n / log d), since d patients are compared in each row");
        prints("  call stack: one call for each row, 6 deep at most for 1,000 patients");
        prints("  space: O(n), one array and no pointers");
        prints("  the four below a place lie side by side in memory, which a real computer reads quickly");
        prints("  already in Java: nothing; java.util.PriorityQueue always has two ways down");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A long way up",
            "Four below each, instead of two",
            "Somebody very urgent",
            "The first is called in",
            "How many ways are best?",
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
