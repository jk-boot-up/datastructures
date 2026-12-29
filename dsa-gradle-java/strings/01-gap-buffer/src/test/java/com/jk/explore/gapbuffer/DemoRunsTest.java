package com.jk.explore.gapbuffer;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GapBufferDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void typingInTheMiddleOfAText() {
        prints("  a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on");
        prints("  in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed");
    }

    @Test
    void aGapAtTheCursor() {
        prints("  the trick: keep the free places where the cursor is, shown as dots here");
        prints("  [Dear An,....]  8 letters, 4 free places");
    }

    @Test
    void theCursorMoves() {
        prints("  an n is missing, so the cursor goes one place back, and the comma jumps over the gap: 1 move");
        prints("  [Dear An....,]");
        prints("  the n goes into the gap: 0 moves");
        prints("  [Dear Ann...,]");
    }

    @Test
    void deletingMakesTheGapLarger() {
        prints("  the cursor goes behind the first word: 4 moves");
        prints("  [Dear... Ann,]");
        prints("  the word is deleted, and the gap just begins earlier: 0 moves");
        prints("  [....... Ann,]");
        prints("  another word is typed");
        prints("  [Hello.. Ann,]");
    }

    @Test
    void theGapIsFull() {
        prints("  five more letters, but only 2 free places: the array is doubled, and 12 letters are copied once");
        prints("  [Hello dear......... Ann,]");
        prints("  the text is: Hello dear Ann,");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a text of 10,000 letters: a jump to the middle takes 5,000 moves, once");
        prints("  1,000 letters typed there, one after another: best 0, average 0.0, worst 0 moves");
        prints("  1,000 letters, each typed at quite another place: best 12, average 3,608.2, worst 10,515 moves");
        prints("  type: O(1) on average, O(n) when the gap is full; deleteBefore, deleteAfter and charAt: O(1)");
        prints("  moveTo: best O(1), average and worst O(n), but a cursor mostly stays close to where it was");
        prints("  space: O(n), the text and the gap, and never more than twice the longest text so far");
        prints("  already in Java: javax.swing.text.GapContent, for the text fields of Swing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Typing in the middle of a text",
            "A gap at the cursor",
            "The cursor moves",
            "Deleting makes the gap larger",
            "The gap is full",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
