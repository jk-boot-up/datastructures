package com.jk.explore.suffixarray;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = SuffixArrayDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aPhraseCanBeginAnywhere() {
        prints("  a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word");
        prints("  without help, the whole book has to be read, for every phrase again");
    }

    @Test
    void allEndingsOfAText() {
        prints("  take the text banana; it has 6 endings, one from each letter on:");
        prints("    0 banana");
        prints("    1 anana");
        prints("    2 nana");
        prints("    3 ana");
        prints("    4 na");
        prints("    5 a");
        prints("  every phrase in the text is the beginning of one of them");
    }

    @Test
    void sortedAsInADictionary() {
        prints("    5 a");
        prints("    3 ana");
        prints("    1 anana");
        prints("    0 banana");
        prints("    4 na");
        prints("    2 nana");
        prints("  only the numbers are stored, not the endings: 5 3 1 0 4 2");
    }

    @Test
    void findingAPhrase() {
        prints("  where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary");
        prints("  all endings that begin with it stand together: it is at 3 and 1, after 6 looks");
        prints("  nan is there 1 time, and nab 0 times");
    }

    @Test
    void whatIsThereTwice() {
        prints("  endings that begin alike are neighbours, so compare each one with the next");
        prints("  the longest phrase that is there twice: ana");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a book with 5,130 letters: treasure is at 3,994, after 24 looks, and reading up to it takes 3,994");
        prints("  1,000 other phrases of 20 letters: best 24, average 24.8, worst 26 looks");
        prints("  count and find: O(m log n), for a phrase of m letters in a text of n, at best and at worst");
        prints("  to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike");
        prints("  space: O(n), one number for each letter of the text");
        prints("  the price: when the text changes, the endings have to be sorted again");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A phrase can begin anywhere",
            "All endings of a text",
            "Sorted as in a dictionary",
            "Finding a phrase",
            "What is there twice",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
