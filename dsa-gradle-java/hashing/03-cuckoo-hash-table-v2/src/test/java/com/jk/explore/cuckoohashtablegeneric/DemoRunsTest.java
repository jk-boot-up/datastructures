package com.jk.explore.cuckoohashtablegeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericCuckooHashTableDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aQuickTableWithSlowDays() {
        prints("  in an ordinary hash table, unlucky keys pile up, and one search may walk past them all");
        prints("  this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it");
    }

    @Test
    void twoLockersForEveryGuest() {
        prints("  Ann has locker A1 or B2");
        prints("  Cat has locker A6 or B2");
        prints("  both row A lockers are free, so the coats go in:");
        prints("    row A: - Ann - - - - Cat -");
        prints("    row B: - - - - - - - -");
    }

    @Test
    void pushedOutLikeAnEggFromANest() {
        prints("  Dan has locker A1 or B0");
        prints("  Dan's coat takes A1, and Ann's moves to its other locker: 1 move");
        prints("    row A: - Dan - - - - Cat -");
        prints("    row B: - - Ann - - - - -");
        prints("  Leo has locker A6 or B2");
        prints("  Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: 3 moves");
        prints("    row A: - Ann - - - - Leo -");
        prints("    row B: Dan - Cat - - - - -");
        prints("  get(Dan) = grey coat: 2 looks, and never more");
    }

    @Test
    void threeCoatsTwoLockers() {
        prints("  Ida has locker A6 or B2");
        prints("  so have Leo and Cat: the three would push each other round for ever");
        prints("  after 32 moves the cloakroom gives up and doubles its rows, and then once more, to 32 lockers:");
        prints("    row A: - Ann - - - - Ida - - - - - - - - - - Dan - - - - Leo - - - - - - - - -");
        prints("    row B: - - - - - - - - - - Cat - - - - - - - - - - - - - - - - - - - - -");
        prints("  with more lockers the three have different ones, and 5 coats hang safely");
        prints("  remove(Cat) = blue coat, and get(Cat) = null");
        prints("  but no number of lockers can part three names with one hash: a third key with the same hash: BBBB");
    }

    @Test
    void anyKeyWithAHashCode() {
        prints("  GenericCuckooHashTable<Integer, String>, by ticket number: locker for 107");
        prints("  both slots are worked out from the one hashCode, so a key type needs nothing extra");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  get among 1,000: best 1, average 1.3, worst 2 looks");
        prints("  put, 1,000 times: best 0, average 1.9, worst 227 moves, the worst when the rows had to grow");
        prints("  get and remove: O(1) even in the worst case; put: O(1) on average, O(n) at worst");
        prints("  space: O(n), with 4,096 lockers for 1,000 coats: more than half must stay empty, or the moves never end");
        prints("  already in Java: nothing; HashMap uses chains");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A quick table with slow days",
            "Two lockers for every guest",
            "Pushed out, like an egg from a nest",
            "Three coats, two lockers",
            "Any key with a hash code",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
