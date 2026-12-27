package com.jk.explore.hashsetgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveChainedHashSetDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aQueueAtTheDoor() {
        prints("  1,000 names on paper, and each guest waits while the list is read: 500.5 names on average");
        prints("  someone who is not invited waits longest, for all 1,000");
    }

    @Test
    void isThisNameIn() {
        prints("  the family's list: {Dan, Ann, Ben, Cat}");
        prints("  the order comes from the hashes, not from who was written down first");
        prints("  contains(Cat) = true: 1 comparison");
        prints("  contains(Zoe) = false: 0 comparisons");
    }

    @Test
    void neverInTwice() {
        prints("  add(Ann) = false, because Ann is in already, and there are still 4 names");
        prints("  add(Eve) = true, and now there are 5");
        prints("  remove(Dan) = true, and remove(Dan) again = false");
    }

    @Test
    void twoListsOneParty() {
        prints("  family: {Ann, Ben, Eve, Cat}");
        prints("  friends: {Eve, Gus, Fay, Cat}");
        prints("  union, for the invitations: {Ann, Ben, Eve, Gus, Fay, Cat}, with nobody invited twice");
        prints("  intersection, on both lists: {Eve, Cat}");
    }

    @Test
    void anyElementWithAHashCode() {
        prints("  GenericRecursiveChainedHashSet<Guest> holds 2 guests called Ann, from different streets");
        prints("  contains(Ann from Mill Lane) = true, though it is asked with a new Guest object");
        prints("  with a class that has no equals and hashCode of its own, that answer would be false");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 guests, asking for one who is in: best 1, average 1.4, worst 3 comparisons");
        prints("  1,000 guests, asking for one who is not: best 0, average 1.2, worst 3 comparisons");
        prints("  1,024 names chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons");
        prints("  contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average");
        prints("  call stack: one call for each node of a chain, up to 1,024 deep on the unlucky list");
        prints("  space: O(n), one node for each name");
        prints("  already in Java: java.util.HashSet, which is a HashMap that ignores its values");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A queue at the door",
            "Is this name in?",
            "Never in twice",
            "Two lists, one party",
            "Any element with a hash code",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
