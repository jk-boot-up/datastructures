package com.jk.explore.avltreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveAvlTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void anUnfairGame() {
        prints("  in the game of higher or lower, a good first question splits the numbers in two halves");
        prints("  but let 1, 2, 3, 4, 5, 6, 7 arrive in that order, and a plain search tree asks: is it 1? is it 2? is it 3?");
        prints("  each number hangs to the right of the last, so finding 7 takes 7 questions");
    }

    @Test
    void aRuleThatKeepsItFair() {
        prints("  at every number, the left and right sides may differ by one row at most");
        prints("  1 and 2, as (left, key, right): (- 1 2), no rows on the left and one on the right, which is allowed");
    }

    @Test
    void oneTurn() {
        prints("  3 would make it (- 1 (- 2 3)): no rows on the left of 1, but two on the right");
        prints("  so 2 comes up and 1 goes down on its left: (1 2 3)");
        prints("  the order is still 1, 2, 3; only the first question has changed");
    }

    @Test
    void theOtherNumbersArrive() {
        prints("  4 arrives: (1 2 (- 3 4))");
        prints("  5 arrives: (1 2 (3 4 5))");
        prints("  6 arrives: ((1 2 3) 4 (- 5 6))");
        prints("  7 arrives: ((1 2 3) 4 (5 6 7))");
        prints("  finding 7 now takes 3 questions, not 7");
    }

    @Test
    void twoTurns() {
        prints("  10, 30 and then 20 would make (- 10 (20 30 -)): the extra row is on the inside");
        prints("  one turn puts 20 above 30, and a second puts it above 10: (10 20 30)");
    }

    @Test
    void numbersTakenOut() {
        prints("  without 1 and 3: (2 4 (5 6 7))");
        prints("  without 2 the left of 4 is empty and the right has two rows, so 6 comes up: ((- 4 5) 6 7)");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveAvlTree<Player>, ordered by name: Ann (31), Ben (9), Cat (54)");
        prints("  they came in order of name, and the first question is still the middle one: Ben (9)");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 numbers that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons");
        prints("  1,000 numbers that arrived sorted: best 1, average 9.0, worst 10 comparisons");
        prints("  a plain search tree needs 1,000 comparisons for the worst of the sorted ones");
        prints("  the price: 665 turns while the mixed ones arrived, and 990 for the sorted ones, each O(1)");
        prints("  contains, insert and remove: O(log n) on average and at worst; best O(1), when the root is the one sought");
        prints("  call stack: 11 calls deep to look for a number beyond the last one");
        prints("  it cannot overflow: even a million numbers never make more than 28 rows");
        prints("  space: O(n), two pointers and a height for each key");
        prints("  already in Java: java.util.TreeSet does the same job, with a red-black tree inside");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"An unfair game",
            "A rule that keeps it fair",
            "One turn",
            "The other numbers arrive",
            "Two turns",
            "Numbers taken out",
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
