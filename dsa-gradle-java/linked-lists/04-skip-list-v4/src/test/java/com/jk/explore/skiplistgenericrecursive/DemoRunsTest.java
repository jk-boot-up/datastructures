package com.jk.explore.skiplistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveSkipListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aTrainThatStopsEverywhere() {
        prints("  16 stations in order of kilometre, in one sorted linked list");
        prints("  find Marden, km 57: Marden after 13 steps, one station at a time");
        prints("  binary search cannot help: a linked list has no middle to jump to");
    }

    @Test
    void expressLinesAboveIt() {
        prints("  level 4: Hailey Pinner");
        prints("  level 3: Denby Hailey Lydd Pinner");
        prints("  level 2: Bexley Denby Farley Hailey Jarrow Lydd Norley Pinner");
        prints("  level 1: Ashford Bexley Carlton Denby Elstow Farley Garston Hailey Ickford Jarrow Kelby Lydd Marden Norley Oakley Pinner");
        prints("  30 forward pointers for 16 stations, instead of 16");
    }

    @Test
    void rideTheExpressThenChange() {
        prints("  find km 57: Marden after 3 steps, 6 calls deep: each call is one move, forward or down");
        prints("  find km 60: no station after 4 steps, because Norley at km 62 is already too far");
    }

    @Test
    void aStationOpensAndOneCloses() {
        prints("  insert Quarry at km 50: the coin puts it on 1 level, 2 pointers set");
        prints("  remove Hailey, which was on 4 levels: 4 pointers changed, one on each");
        prints("  nothing is shifted, and no other station changes its levels");
        prints("  insert at km 50 again: duplicate key 50");
    }

    @Test
    void anyKeyThatHasAnOrder() {
        prints("  GenericRecursiveSkipList<String, Integer>, from a name to its kilometre: Marden is at 57");
        prints("  the keys are compared with compareTo, so a key type without an order does not compile");
    }

    @Test
    void anUnluckyCoin() {
        prints("  every toss is tails, so there is 1 level and no express: 13 steps to Marden again");
        prints("  the shape depends on the coin and never on the order the stations are added");
        prints("  with 1,000,000 stations and that coin, the recursive search ends in a StackOverflowError");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  find among 1,000: best 1, average 9.7, worst 24 steps, on 11 levels");
        prints("  one sorted linked list: best 1, average 500.5, worst 1,000 steps");
        prints("  find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens");
        prints("  call stack: at most 34 calls deep, one for each move; the loop needs O(1)");
        prints("  space: 2,031 forward pointers for 1,000 stations, about 2 each: O(n)");
        prints("  already in Java: java.util.concurrent.ConcurrentSkipListMap");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A train that stops everywhere",
            "Express lines above it",
            "Ride the express, then change",
            "A station opens, and one closes",
            "Any key that has an order",
            "An unlucky coin",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
