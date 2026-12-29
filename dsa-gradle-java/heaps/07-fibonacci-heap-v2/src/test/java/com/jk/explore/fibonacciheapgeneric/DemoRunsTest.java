package com.jk.explore.fibonacciheapgeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericFibonacciHeapDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aSatnavLooksForTheQuickestWay() {
        prints("  Home in 0: Ash takes 4");
        prints("  Home in 0: Bay takes 9");
        prints("  Ash in 4: Bay took 9, and this way takes 7");
        prints("  Ash in 4: Cove takes 12");
        prints("  Bay in 7: Cove took 12, and this way takes 9");
        prints("  Bay in 7: Dale takes 14");
        prints("  Cove in 9: Dale took 14, and this way takes 12");
        prints("  the quickest way to Dale takes 12 minutes");
        prints("  it always goes on from the nearest town, and it often finds a better time for a town it knows");
        prints("  so there are few removals, and very many times that become smaller, and those should be quick");
    }

    @Test
    void aNewTimeIsATreeOfItsOwn() {
        prints("  nine times come in, and each stands alone in a ring: 3 | 12 | 7 | 15 | 9 | 20 | 11 | 18 | 14");
        prints("  nothing is tidied up; the heap only remembers the smallest, 3");
    }

    @Test
    void tidiedUpWhenTheFirstOneLeaves() {
        prints("  3 leaves, and trees with equally many right below the top are joined, 7 times");
        prints("  as top(those below): 7(12 9(15) 11(20 14(18)))");
    }

    @Test
    void aTimeBecomesSmaller() {
        prints("  the 20 becomes a 6, which is less than the 11 above it, so it is taken off: 1 cut");
        prints("  6 | 7(12 9(15) 11*(14(18)))");
        prints("  the star says that the 11 has lost one");
    }

    @Test
    void nobodyLosesTwo() {
        prints("  the 14 becomes a 5 and is taken off, and the 18 below it comes along");
        prints("  the 11 has now lost a second one, so it is taken off as well: 2 cuts");
        prints("  5(18) | 6 | 7(12 9(15)) | 11");
        prints("  so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers");
        prints("  taken out one after another: 5, 6, 7, 9, 11, 12, 15, 18");
    }

    @Test
    void anyElementWithAnOrder() {
        prints("  GenericFibonacciHeap<Way>: the best is 45 min, 60 km");
        prints("  the other way is now just as quick, and shorter, so the best is 45 min, 38 km");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 times come in, with nothing to do; the first removal after that joins 994 trees");
        prints("  each of the 1,000 becomes smaller: best 0, average 0.6, worst 4 cuts");
        prints("  all 1,000 are taken out: best 0, average 7.0, worst 564 trees joined");
        prints("  first, insert and merge: O(1); decrease: O(1) on average over many");
        prints("  removeFirst: average O(log n) over many, worst O(n) for a single one");
        prints("  space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A satnav looks for the quickest way",
            "A new time is a tree of its own",
            "Tidied up when the first one leaves",
            "A time becomes smaller",
            "Nobody loses two",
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
