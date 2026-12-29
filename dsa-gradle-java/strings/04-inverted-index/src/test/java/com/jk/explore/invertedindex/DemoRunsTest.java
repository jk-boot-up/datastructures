package com.jk.explore.invertedindex;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = InvertedIndexDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aCookbookWithoutAnIndex() {
        prints("  page 1: Apple pie with cream");
        prints("  page 2: Pear and apple salad");
        prints("  page 3: Pear pie");
        prints("  page 4: Cream of tomato soup");
        prints("  page 5: Apple soup with cream");
        prints("  I have apples; what can I cook? without help, I have to read the whole book");
    }

    @Test
    void theIndexAtTheBack() {
        prints("  so go through the book once, and write down for each word on which pages it is");
        prints("    and 2");
        prints("    apple 1, 2, 5");
        prints("    cream 1, 4, 5");
        prints("    of 4");
        prints("    pear 2, 3");
        prints("    pie 1, 3");
        prints("    salad 2");
        prints("    soup 4, 5");
        prints("    tomato 4");
        prints("    with 1, 5");
        prints("  a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted");
    }

    @Test
    void lookingUpAWord() {
        prints("  apple is on the pages 1, 2, 5");
        prints("  banana? it is nowhere in the book");
        prints("  the words are in a hash table, so the right one is found at once");
    }

    @Test
    void twoWordsAtOnce() {
        prints("  apples and cream: apple 1, 2, 5 and cream 1, 4, 5");
        prints("  walk through both lists side by side, and always go on where the page is smaller");
        prints("  both words are on the pages 1, 5, found in 4 steps");
        prints("  pears and cream: none");
    }

    @Test
    void oneMorePage() {
        prints("  page 6 is about pear cake with cream, cream, and more cream");
        prints("  6 goes to the end of each list, and only once: cream 1, 4, 5, 6");
        prints("  pears and cream: 6");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a book with 1,000 pages and 100,000 words, 1,000 of them different");
        prints("  each word looked up once: best 1, average 2.3, worst 5 looks, and reading the book takes 100,000");
        prints("  pages with two words: best 137, average 169.9, worst 179 steps");
        prints("  find: best and average O(1), worst O(w) for w words, when all are in the same bucket");
        prints("  pagesWithBoth: O(a + b), for words on a and on b pages; addPage: O(1) on average for each word");
        prints("  space: O(p), one number for each word on each page");
        prints("  every search engine is built around such an index");
        prints("  already in Java: nothing, but the library Lucene is made for it");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A cookbook without an index",
            "The index at the back",
            "Looking up a word",
            "Two words at once",
            "One more page",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
