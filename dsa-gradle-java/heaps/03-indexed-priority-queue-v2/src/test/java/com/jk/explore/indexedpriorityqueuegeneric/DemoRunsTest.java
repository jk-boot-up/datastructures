package com.jk.explore.indexedpriorityqueuegeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericIndexedPriorityQueueDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aBoardThatKeepsChanging() {
        prints("  an airport wants to know which flight leaves next, and a heap has that one always at the front");
        prints("  but then a flight is delayed, and a heap cannot say where that flight is");
        prints("  among 1,000 flights, looking for it takes 500.5 looks on average");
    }

    @Test
    void everyFlightKnowsItsPlace() {
        prints("  the heap, row by row: Rome 9:05 / Lima 9:10, Delhi 9:20 / Oslo 9:30, Paris 9:40, Cairo 9:50");
        prints("  a second array has the place of each flight: Oslo 3, Rome 0, Cairo 5, Lima 1, Paris 4, Delhi 2");
        prints("  whenever a flight moves in the heap, its place is written down again");
    }

    @Test
    void aFlightIsDelayed() {
        prints("  Rome is now at 9:45; it is found at place 0 in one step, and sinks: 2 moves");
        prints("  Lima 9:10 / Oslo 9:30, Delhi 9:20 / Rome 9:45, Paris 9:40, Cairo 9:50");
    }

    @Test
    void aFlightIsBroughtForward() {
        prints("  Cairo is now at 9:00; it is found at place 5, and climbs: 2 moves");
        prints("  Cairo 9:00 / Oslo 9:30, Lima 9:10 / Rome 9:45, Paris 9:40, Delhi 9:20");
    }

    @Test
    void aFlightIsCancelled() {
        prints("  Oslo is taken out of place 1, and the last flight in the heap, Delhi, goes there");
        prints("  it would climb or sink from there, but here it is right already: Cairo 9:00 / Delhi 9:20, Lima 9:10 / Rome 9:45, Paris 9:40");
    }

    @Test
    void oneAfterAnotherTheyLeave() {
        prints("  Cairo 9:00, Lima 9:10, Delhi 9:20, Paris 9:40, Rome 9:45");
        prints("  and once more: underflow: the queue is empty");
    }

    @Test
    void anyPriorityWithAnOrder() {
        prints("  GenericIndexedPriorityQueue<Departure>: Cairo was first, and is moved to day 3 at 6");
        prints("  now the first is Rome, on day 1 at 17");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 flights, and each gets a new time: best 0, average 1.2, worst 9 moves");
        prints("  first, contains and placeOf: O(1); insert: O(1) on average, O(log n) at worst");
        prints("  change, remove and removeFirst: O(log n) at worst");
        prints("  in a plain heap, a change is O(n), because the flight has to be looked for");
        prints("  space: O(n), three arrays with one place for each flight");
        prints("  a satnav looks for the shortest way like this: a better way to a town changes its place in the queue");
        prints("  already in Java: nothing; java.util.PriorityQueue has to search before it can remove");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A board that keeps changing",
            "Every flight knows its place",
            "A flight is delayed",
            "A flight is brought forward",
            "A flight is cancelled",
            "One after another they leave",
            "Any priority with an order",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
