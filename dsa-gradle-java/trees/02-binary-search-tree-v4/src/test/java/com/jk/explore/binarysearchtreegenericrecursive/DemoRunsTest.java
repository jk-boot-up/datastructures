package com.jk.explore.binarysearchtreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBinarySearchTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void higherOrLower() {
        prints("  a number between 1 and 100: is it 50? higher; is it 75? lower; is it 62? yes");
        prints("  every answer throws away half of what is left, so 7 questions are always enough");
        prints("  a sorted array can be searched like that, but a new number has to push the others along");
    }

    @Test
    void questionsInATree() {
        prints("  50 is asked first, so it is the root; 25 is lower and goes left; 75 is higher and goes right");
        prints("  as (left, key, right): ((12 25 37) 50 (62 75 87))");
    }

    @Test
    void playingTheGame() {
        prints("  contains(37) = true: lower than 50, higher than 25, found: 3 comparisons");
        prints("  contains(40) = false: higher than 37, and nothing is there: 3 comparisons");
        prints("  that empty place is exactly where 40 belongs, so insert(40) puts it there: ((12 25 (- 37 40)) 50 (62 75 87))");
    }

    @Test
    void allInOrder() {
        prints("  left side, key, right side: 12, 25, 37, 40, 50, 62, 75, 87");
        prints("  min() = 12, as far left as possible; max() = 87, as far right");
    }

    @Test
    void numbersTakenOut() {
        prints("  12 has nothing below it, so it just goes: ((- 25 (- 37 40)) 50 (62 75 87))");
        prints("  37 has one side, and that side takes its place: ((- 25 40) 50 (62 75 87))");
        prints("  50 has two sides, so the next larger number, 62, takes its place: ((- 25 40) 62 (- 75 87))");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveBinarySearchTree<Guess>, ordered by the number: 18 by Cat, 41 by Ann, 73 by Ben");
        prints("  the tree asks compareTo and nothing else, so a type without an order does not compile");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 numbers that arrived in a mixed order: best 1, average 11.6, worst 23 comparisons");
        prints("  1,000 numbers that arrived sorted: best 1, average 500.5, worst 1,000 comparisons");
        prints("  sorted, every number is higher than the last, so the tree is one long line to the right");
        prints("  contains, insert and remove: O(height), which is O(log n) on average and O(n) at worst");
        prints("  call stack: up to 23 calls deep in the mixed tree, and 1,000 in the sorted one");
        prints("  space: O(n), two pointers for each key");
        prints("  already in Java: java.util.TreeSet, which also keeps itself balanced");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Higher or lower?",
            "Questions in a tree",
            "Playing the game",
            "All in order",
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
