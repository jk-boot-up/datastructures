package com.jk.explore.consistenthashringgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveHashRingDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void oneBranchMoreAndEveryBookMoves() {
        prints("  1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch");
        prints("  a fourth branch opens, so now it is divided by 4, and 752 of the 1,000 books have to move");
    }

    @Test
    void branchesAndBooksOnOneCircle() {
        prints("  West is at 105 degrees");
        prints("  East is at 234 degrees");
        prints("  North is at 285 degrees");
        prints("  Emma is at 153 degrees, and goes round to East");
        prints("  Persuasion is at 21 degrees, and goes round to West");
        prints("  Dubliners is at 302 degrees, and goes round to West");
    }

    @Test
    void fairShares() {
        prints("  with 1 point each: North 136, East 350, West 514 books, because the gaps are not equal");
        prints("  with 100 points each: North 337, East 281, West 382, because many gaps even out");
    }

    @Test
    void theFourthBranchOpens() {
        prints("  North 293, East 225, West 241, South 241");
        prints("  241 books move, all of them to South; every other book stays where it was");
    }

    @Test
    void aBranchCloses() {
        prints("  North 391, West 314, South 295");
        prints("  225 books move: exactly the ones East had");
    }

    @Test
    void anyNodeAnyKey() {
        prints("  GenericRecursiveHashRing<Integer, Integer>, from a customer's number to a machine: customer 5001 is on machine 2");
        prints("  a branch is found by its name alone, so changing its shelves does not move its books");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  finding a book's branch among 300 points: best 8, average 8.3, worst 9 comparisons");
        prints("  that is O(log p) for p points, in the best, average and worst case alike");
        prints("  call stack: 9 calls at most, because every call halves what is left");
        prints("  opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all");
        prints("  space: O(p); more points mean fairer shares and a bigger array");
        prints("  already in Java: nothing; java.util.TreeMap and its ceilingEntry can hold the points");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"One branch more, and every book moves",
            "Branches and books on one circle",
            "Fair shares",
            "The fourth branch opens",
            "A branch closes",
            "Any node, any key",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
