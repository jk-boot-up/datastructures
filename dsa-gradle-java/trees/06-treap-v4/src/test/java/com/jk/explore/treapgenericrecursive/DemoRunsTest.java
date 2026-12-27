package com.jk.explore.treapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveTreapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void ticketsComeInOrder() {
        prints("  a ticket office gives out ticket 1, then 2, then 3, and must find any of them quickly");
        prints("  that is the worst order for a plain search tree, which becomes one long line");
        prints("  tickets in a random order would make a low tree, but nobody can choose the order");
    }

    @Test
    void aNumberOutOfAHat() {
        prints("  so every ticket also draws a number, and a higher number goes above a lower one");
        prints("  ticket 1 draws 40, 2 draws 90 and 3 draws 10");
        prints("  as (left, ticket:draw, right): (1:40 2:90 3:10)");
        prints("  from left to right the tickets are in order; from top to bottom the draws go down");
    }

    @Test
    void aNewTicket() {
        prints("  ticket 4 draws 70: below 90, but above 10, so 3 goes down on its left");
        prints("  (1:40 2:90 (3:10 4:70 -))");
    }

    @Test
    void aLuckyDraw() {
        prints("  ticket 5 draws 95, the highest, so it goes to the very top, with all smaller tickets on its left");
        prints("  ((1:40 2:90 (3:10 4:70 -)) 5:95 -)");
        prints("  6 draws 60 and 7 draws 80: ((1:40 2:90 (3:10 4:70 -)) 5:95 (6:60 7:80 -))");
    }

    @Test
    void aTicketIsFinished() {
        prints("  ticket 5 leaves two parts, the smaller tickets and the larger ones");
        prints("  they are merged: again and again, the top with the higher draw goes above: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))");
        prints("  contains(5) = false and contains(6) = true; the tickets left are 1, 2, 3, 4, 6, 7");
    }

    @Test
    void theOrderTheyCameInDoesNotMatter() {
        prints("  the same tickets with the same draws, given out in another order: (1:40 2:90 ((3:10 4:70 6:60) 7:80 -))");
        prints("  it is the same tree, because only the draws decide who is above whom");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveTreap<Ticket>, ordered by number: 10 Ben, 11 Cat, 12 Ann");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 tickets that arrived in a mixed order: best 1, average 12.1, worst 24 comparisons");
        prints("  1,000 tickets that arrived in order: best 1, average 11.3, worst 20 comparisons");
        prints("  1,000 tickets whose draws happen to be in order too: best 1, average 500.5, worst 1,000 comparisons");
        prints("  no order of arrival can cause that bad day, only the draws, and they are next to impossible");
        prints("  contains, insert and remove: best O(1) for the ticket at the top, average O(log n), worst O(n)");
        prints("  call stack: one call for each row, 20 deep at most for the tickets that arrived in order");
        prints("  space: O(n), two pointers and one drawn number for each ticket");
        prints("  already in Java: nothing; ConcurrentSkipListSet also uses chance to stay fast");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Tickets come in order",
            "A number out of a hat",
            "A new ticket",
            "A lucky draw",
            "A ticket is finished",
            "The order they came in does not matter",
            "Any key with an order",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
