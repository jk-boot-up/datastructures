package com.jk.explore.binaryheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBinaryHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whoIsSeenNext() {
        prints("  in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait");
        prints("  in order of arrival, somebody with a 1 might sit behind ten with a 9");
        prints("  in a list kept in order, every new patient pushes others along, and in a big one that is slow");
    }

    @Test
    void onlyTheFrontHasToBeRight() {
        prints("  nobody asks who is fifth; only who is first has to be known, so a little order is enough");
        prints("  the rule: nobody is more urgent than the one just above");
        prints("  5, 3, 8, 6, 4, 7 have arrived, row by row: 3 / 4 7 / 6 5 8");
    }

    @Test
    void aTreeWithoutPointers() {
        prints("  every row is full before the next begins, so the rows fit in an array without gaps: [3, 4, 7, 6, 5, 8]");
        prints("  above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2");
        prints("  the 5 is at place 4, so above it is place 1, the 4");
    }

    @Test
    void somebodyVeryUrgent() {
        prints("  a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above");
        prints("  after 2 moves it is at the front: 1 / 4 3 / 6 5 8 7");
    }

    @Test
    void theFirstIsCalledIn() {
        prints("  1 leaves, and the last one, 7, takes the empty place at the front");
        prints("  there it sinks, always changing places with the more urgent of the two below: 1 move");
        prints("  3 / 4 7 / 6 5 8");
        prints("  called in one after another: 3, 4, 5, 6, 7, 8");
        prints("  and once more: underflow: the heap is empty");
    }

    @Test
    void aWholeBusAtOnce() {
        prints("  seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4");
        prints("  the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first");
        prints("  1 / 2 4 / 5 6 7 9");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericRecursiveBinaryHeap<Patient>, ordered by urgency: Ben 2, then Cat 4, then Ann 6");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 patients in a mixed order, each put in: best 0, average 1.2, worst 8 moves");
        prints("  and each called in: best 0, average 7.3, worst 9 moves");
        prints("  1,000 who each are more urgent than all before: 7,987 moves one by one, and never more than 994 all at once");
        prints("  first: O(1); insert: O(1) on average, O(log n) at worst; removeFirst: O(log n); all at once: O(n)");
        prints("  finding any other patient: O(n), because only the front is in order");
        prints("  call stack: one call for each row, 10 deep at most for 1,000 patients");
        prints("  space: O(n), one array and no pointers");
        prints("  already in Java: java.util.PriorityQueue is such a heap");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Who is seen next?",
            "Only the front has to be right",
            "A tree without pointers",
            "Somebody very urgent",
            "The first is called in",
            "A whole bus at once",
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
