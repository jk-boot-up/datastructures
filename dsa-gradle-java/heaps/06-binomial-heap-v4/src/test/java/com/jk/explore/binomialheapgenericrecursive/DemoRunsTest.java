package com.jk.explore.binomialheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBinomialHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void twoWinnersPlay() {
        prints("  a chess club wants to know its best player, and each one has a place in the ranking, where 1 is the best");
        prints("  players 6 and 2 play, and 2 wins, as winner(loser): 2(6)");
        prints("  9 and 4 play, and then the two winners play: 2(4(9) 6)");
        prints("  so one game makes a tournament of twice the size: 1, 2, 4, 8 players");
    }

    @Test
    void everyNumberIsASumOfThese() {
        prints("  the North club has 7 players, and 7 is 1 + 2 + 4: 5 | 1(8) | 2(4(9) 6)");
        prints("  the South club has 3 players, and 3 is 1 + 2: 10 | 3(7)");
        prints("  there are never two tournaments of the same size, for those two would become one");
    }

    @Test
    void mergingIsAdding() {
        prints("  1 and 1 make a 2; now there are three of size 2, so two of them make a 4; and 4 and 4 make an 8");
        prints("  the clubs are one after 3 games, with 10 players, and 10 is 2 + 8");
        prints("  3(7) | 1(2(4(9) 6) 5(10) 8)");
    }

    @Test
    void theBestPlayerLeaves() {
        prints("  the winners are compared, and 1 is the best and leaves");
        prints("  the three below, with their own players, are tournaments of 1, 2 and 4, and are merged with the rest");
        prints("  3 comparisons in all, and 9 is 1 + 8: 8 | 2(3(5(10) 7) 4(9) 6)");
    }

    @Test
    void fromTheBestToTheLast() {
        prints("  2, 3, 4, 5, 6, 7, 8, 9, 10");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericRecursiveBinomialHeap<Player>: Ben 10, then Cat 20, then Ann 30");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 players join, one after another: best 0, average 1.0, worst 9 comparisons");
        prints("  two clubs of 1,000 become one: 6 comparisons");
        prints("  the best one leaves, 2,000 times: best 0, average 11.8, worst 18 comparisons");
        prints("  insert: O(1) on average, O(log n) at worst; first, merge and removeFirst: O(log n)");
        prints("  call stack: one call for each size, never more than 12 deep here, so it cannot overflow");
        prints("  space: O(n), two pointers and one number for each player");
        prints("  already in Java: nothing that can be merged like this");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Two winners play",
            "Every number is a sum of these",
            "Merging is adding",
            "The best player leaves",
            "From the best to the last",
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
