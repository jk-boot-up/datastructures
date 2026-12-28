package com.jk.explore.intervaltreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveIntervalTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void isTheRoomFree() {
        prints("  a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock");
        prints("  before a new one goes in, somebody asks which meetings clash with it");
        prints("  in a list, every meeting has to be looked at, since a long one may have started early");
    }

    @Test
    void inOrderOfTheStart() {
        prints("  so keep them in a search tree, with earlier starts to the left and later ones to the right");
        prints("  and let each node know the latest end in its part, written here after a slash");
        prints("  ((8-11 9-10/11 -) 11-12/18 (13-14 14-16/18 15-18))");
    }

    @Test
    void wholePartsLeftOut() {
        prints("  12-13: free, after looking at 3 meetings of 6");
        prints("  all to the left of 11-12 has ended by 11, so none of it was looked at");
        prints("  16-17: clashes with 15-18, found after 3");
        prints("  14-16 is no clash: it ends just when the new meeting starts");
    }

    @Test
    void everybodyToBeAsked() {
        prints("  10-14 clashes with 8-11, 11-12, 13-14");
    }

    @Test
    void aMeetingCalledOff() {
        prints("  without 15-18, the latest ends above it are earlier: ((8-11 9-10/11 -) 11-12/16 (13-14 14-16/16 -))");
        prints("  now 16-17 is free");
    }

    @Test
    void timesOfOurOwn() {
        prints("  whole hours are not enough, so a record with hours and minutes takes their place");
        prints("  10:00-10:15 clashes with 9:30-10:15");
        prints("  10:00-10:30 clashes with 9:30-10:15, 10:15-11:00");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 meetings booked in a mixed order: best 1, average 11.6, worst 23 meetings looked at");
        prints("  1,000 meetings booked from first to last: best 1, average 500.5, worst 1,000 meetings looked at");
        prints("  in that order each one goes to the right of the last, and the tree is a line");
        prints("  one clash: best O(1), average O(log n), worst O(n); the same for insert and remove");
        prints("  all clashes: average O(k x log n) for k of them, worst O(n)");
        prints("  the turns of an AVL tree would keep it low, and make the worst case O(log n)");
        prints("  call stack: one call for each row, 1,000 deep for the line; a much longer line would overflow it");
        prints("  space: O(n), one node for each meeting");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Is the room free?",
            "In order of the start",
            "Whole parts left out",
            "Everybody to be asked",
            "A meeting called off",
            "Times of our own",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
