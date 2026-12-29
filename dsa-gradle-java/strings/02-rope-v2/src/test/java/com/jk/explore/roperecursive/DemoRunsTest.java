package com.jk.explore.roperecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveRopeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aWordIsMissingInANovel() {
        prints("  in one long row of letters, a new word on the first page pushes all letters of the novel on");
        prints("  in a novel of 100,000 letters, that is 100,000 moves for one word");
    }

    @Test
    void aTextInPieces() {
        prints("  The fox ran home at night.");
        prints("  the fox is old, so cut the text at place 4, and put the new word between the two pieces:");
        prints("  The |old |fox ran home at night.");
        prints("  no letter has moved; a tree joins the 3 pieces, and each joint knows how many letters are below it");
    }

    @Test
    void findingALetter() {
        prints("  what is at place 8? below the top there are 8 letters on the left, places 0 to 7");
        prints("  so go to the right, and there it is the first one: f, after 1 step");
        prints("  and place 5 is on the left, then on the right: l, after 2 steps");
    }

    @Test
    void deletingAWord() {
        prints("  the word home goes, from place 16 up to 21");
        prints("  The |old |fox ran |at night.");
        prints("  its piece is cut in two, and the word is just left out");
        prints("  each piece is a window on a text that was typed once, and that is still there as it was:");
        prints("  The fox ran home at night.");
    }

    @Test
    void neverLeaningToOneSide() {
        prints("  eight more words, each put in at the end");
        prints("  The old fox ran at night. He slept until the sun came up again.");
        prints("  when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves");
        prints("  12 pieces, and at most 6 steps to each of them");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a novel of 100,000 letters in one piece: a letter is found after 0 steps");
        prints("  1,000 times, a few words are put in, somewhere: now there are 111,000 letters in 1,996 pieces");
        prints("  letters all over the novel are found after: best 9, average 11.4, worst 15 steps");
        prints("  call stack: one call for each step and one for the piece, 16 deep at most, so it cannot overflow");
        prints("  charAt: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)");
        prints("  insert: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew");
        prints("  delete: the same for each piece that is touched");
        prints("  space: O(n + p), the letters that were typed, and two nodes for each piece");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A word is missing in a novel",
            "A text in pieces",
            "Finding a letter",
            "Deleting a word",
            "Never leaning to one side",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
