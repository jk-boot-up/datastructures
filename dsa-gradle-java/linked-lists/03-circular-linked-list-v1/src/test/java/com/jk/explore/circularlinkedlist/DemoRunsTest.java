package com.jk.explore.circularlinkedlist;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = CircularLinkedListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void afterTheLastPlayer() {
        prints("  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again");
        prints("  a straight list ends at Dan: every turn needs a check for null, and a jump back to the start");
    }

    @Test
    void joiningTheTwoEnds() {
        prints("  a table for one points back at itself: Ann -> (back to Ann)");
        prints("  Ann -> Ben -> Cat -> Dan -> (back to Ann)");
        prints("  the list keeps one pointer, last = Dan; the first is one step on, last.next = Ann");
        prints("  six turns: Ann, Ben, Cat, Dan, Ann, Ben: 1 step each, and nothing special happens after Dan");
    }

    @Test
    void joiningAndLeavingTheGame() {
        prints("  insertAtEnd(Eve): 0 steps, 3 pointers set");
        prints("  Fay sits down at position 2, and Ann leaves: 1 pointer changed");
        prints("  Ben -> Fay -> Cat -> Dan -> Eve -> (back to Ben)");
        prints("  search(Dan) = 3: that many turns to wait, 4 comparisons");
        prints("  search(Ann) = -1: one whole lap, 5 comparisons");
    }

    @Test
    void goingHome() {
        prints("  deleteAtBeginning() = Ben: 0 steps");
        prints("  deleteAtEnd() = Eve: 2 steps round to the node before it");
        prints("  when nobody is left: underflow: the list is empty");
    }

    @Test
    void lastOneStanding() {
        prints("  five players, and every third one is out: Ann -> Ben -> Cat -> Dan -> Eve -> (back to Ann)");
        prints("  out: Cat, Ann, Eve, Ben; winner Dan, after 8 steps round the table");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  next turn, insert at either end, delete at the beginning: 1 step in every case");
        prints("  search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons");
        prints("  delete at the end: a whole lap to find the node before the last, O(n), every time");
        prints("  space: one node and one pointer for each element, O(n)");
        prints("  already in Java: nothing circular in java.util; games usually keep an index and use % size");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"After the last player",
            "Joining the two ends",
            "Joining and leaving the game",
            "Going home",
            "Last one standing",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
