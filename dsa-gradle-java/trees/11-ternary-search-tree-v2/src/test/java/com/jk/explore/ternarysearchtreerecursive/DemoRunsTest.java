package com.jk.explore.ternarysearchtreerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveTernarySearchTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aWordListThatMustBeSmall() {
        prints("  a spell-checker needs a list of all words, and a trie finds any of them in a few steps");
        prints("  but each node of a trie has 26 places for the next letter, and nearly all are empty");
    }

    @Test
    void oneLetterThreeWaysOn() {
        prints("  here a node has one letter; when it fits, go on in the middle: t>h>e>n*");
        prints("  than fits up to e, where it needs an a: smaller, so to the left of e");
        prints("  as (left letter>middle right), with a star where a word ends: t>h>(a>n* e>n* -)");
        prints("  thin needs an i, to the right of e, and this an s, to the right of its n: t>h>(a>n* e>n* i>(- n* s*))");
        prints("  she and we: (s>h>e* t>h>(a>n* e>n* i>(- n* s*)) w>e*)");
    }

    @Test
    void isItAWord() {
        prints("  contains(this) = true after comparing 6 letters: t, h, e, i, n, s");
        prints("  contains(thus) = false after 4: nothing is to the right of i");
    }

    @Test
    void whatCouldItHaveBeen() {
        prints("  someone could not read a letter: th?n fits than, then, thin");
        prints("  thi? fits thin, this; ??? fits she");
        prints("  at a question mark the search goes all three ways, and otherwise only one");
        prints("  words that start with th, in order: than, then, thin, this");
    }

    @Test
    void aWordTakenOut() {
        prints("  without then, a and i are joined, and 12 nodes are left: (s>h>e* t>h>(a>n* i>(- n* s*) -) w>e*)");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 words that arrived in a mixed order: best 6, average 13.0, worst 20 letters compared");
        prints("  1,000 words that arrived from A to Z: best 6, average 19.5, worst 33 letters compared");
        prints("  in order, each new letter goes to the right of the last, and the letters of one place make a line");
        prints("  contains, insert and remove: O(length + log n) on average; at worst O(length x letters in one place)");
        prints("  best O(1), when the first letter is already missing");
        prints("  call stack: one call for each letter compared, 33 deep for the last word from A to Z");
        prints("  space: 4,110 nodes, as many as a trie, but with 3 ways on in each instead of 26");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A word list that must be small",
            "One letter, three ways on",
            "Is it a word?",
            "What could it have been?",
            "A word taken out",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
