package com.jk.explore.btreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aRoomFullOfDrawers() {
        prints("  a library has a card for every book, in order of the book's number, in drawers along the walls");
        prints("  walking to a drawer takes long; looking through the cards in an open one is quick");
        prints("  a search tree with one card in each drawer means ten walks to find one card in 1,000");
        prints("  so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it");
    }

    @Test
    void theFirstDrawer() {
        prints("  our drawers are small, with room for 3 cards: [10 20 30]");
    }

    @Test
    void aFullDrawerIsSplit() {
        prints("  card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer");
        prints("  ([10] 20 [30 40])");
        prints("  the top drawer now says: below 20, open the left one; above 20, the right one");
    }

    @Test
    void theCatalogueGrowsAtTheTop() {
        prints("  50: ([10] 20 [30 40 50])");
        prints("  60: ([10] 20 [30] 40 [50 60])");
        prints("  70: ([10] 20 [30] 40 [50 60 70])");
        prints("  80: ([10] 20 [30] 40 [50] 60 [70 80])");
        prints("  90: (([10] 20 [30]) 40 ([50] 60 [70 80 90]))");
        prints("  100: (([10] 20 [30]) 40 ([50] 60 [70] 80 [90 100]))");
        prints("  a new row only ever appears at the top, so all the lowest drawers are equally far away");
    }

    @Test
    void findingACard() {
        prints("  contains(70) = true after opening 3 drawers");
        prints("  contains(75) = false after opening 3: below that there is nothing");
    }

    @Test
    void cardsTakenOut() {
        prints("  without 90: (([10] 20 [30]) 40 ([50] 60 [70] 80 [100]))");
        prints("  without 10 its drawer would be empty, so it is joined with the next one: (([20 30] 40 [50]) 60 ([70] 80 [100]))");
        prints("  without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: ([20 30] 40 [50] 60 [70 100])");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveBTree<Book>, ordered by number: 510 Counting, 641 Soups, 790 Chess, 813 Emma");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 cards that arrived in order, up to 3 in a drawer: best 1, average 8.0, worst 9 drawers opened");
        prints("    cards compared: best 3, average 13.5, worst 19");
        prints("    call stack: one call for each row, 9 deep at most");
        prints("  1,000 cards that arrived in order, up to 99 in a drawer: best 1, average 2.0, worst 2 drawers opened");
        prints("    cards compared: best 5, average 12.0, worst 13");
        prints("    call stack: one call for each row, 2 deep at most");
        prints("  about as many cards are compared, but far fewer drawers are opened");
        prints("  a million cards, up to 99 in a drawer, never need more than 4 drawers");
        prints("  contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in");
        prints("  space: O(n), and every drawer but the top one is always about half full or more");
        prints("  already in Java: nothing; databases and file systems are where B-trees live");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A room full of drawers",
            "The first drawer",
            "A full drawer is split",
            "The catalogue grows at the top",
            "Finding a card",
            "Cards taken out",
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
