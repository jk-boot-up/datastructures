package com.jk.explore.bplustreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBPlusTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void everythingFromThisDayToThatDay() {
        prints("  a bank keeps every payment under its day of the year, 1 to 365");
        prints("  people rarely ask for one payment; they ask for all of them between two days");
        prints("  so finding the first one must be quick, and so must going on to the next, and the next");
    }

    @Test
    void pagesAndSignpostsToPages() {
        prints("  our pages are small, with room for 3 payments: [5 12 20]");
        prints("  day 33 does not fit, so the page is split: ([5] 12 [12 20 33])");
        prints("  the 12 at the top is only a signpost, before 12 to the left, from 12 on to the right");
        prints("  the payment of day 12 is still below, with all the others");
    }

    @Test
    void morePayments() {
        prints("  (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([36] 41 [41] 48 [48] 54 [54 64 70]))");
        prints("  every payment is in the lowest row, and each page there points to the page after it");
    }

    @Test
    void oneDay() {
        prints("  get(41) = train, after opening 3 pages, one in each row");
        prints("  get(42) = null");
    }

    @Test
    void fromDay30ToDay60() {
        prints("  33 bread, 36 rent, 41 train, 48 lamp, 54 soap");
        prints("  8 pages opened: 3 on the way down, and the others by reading on to the next page");
    }

    @Test
    void aPaymentTakenBack() {
        prints("  without 36: (([5] 12 [12]) 20 ([20] 33 [33]) 36 ([41] 48 [48] 54 [54 64 70]))");
        prints("  without 41 and 48: (([5] 12 [12]) 20 ([20] 33 [33] 36 [54] 64 [64 70]))");
        prints("  a signpost may keep a day that is gone, because it still points the right way");
        prints("  from 1 to 365: 5 rent, 12 books, 20 shoes, 33 bread, 54 soap, 64 rent, 70 chair");
    }

    @Test
    void anyKeyWithAnOrderAndAnyValue() {
        prints("  GenericRecursiveBPlusTree<Day, Integer>: 2 payments in March, 760 in total");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 payments, up to 99 on a page, finding one: best 2, average 2.0, worst 2 pages opened");
        prints("  get, put and remove: O(log n) in every case, since the entries are always in the lowest row");
        prints("  reading 200 in a row opens 6 pages; finding each one on its own would open 400");
        prints("  a range of m entries: O(log n + m)");
        prints("  call stack: one call for each row, 2 deep here, so it cannot overflow");
        prints("  space: O(n) for the entries, and a few signposts more");
        prints("  already in Java: TreeMap.subMap answers the same question; most databases use B+ trees for it");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Everything from this day to that day",
            "Pages, and signposts to pages",
            "More payments",
            "One day",
            "From day 30 to day 60",
            "A payment taken back",
            "Any key with an order, and any value",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
