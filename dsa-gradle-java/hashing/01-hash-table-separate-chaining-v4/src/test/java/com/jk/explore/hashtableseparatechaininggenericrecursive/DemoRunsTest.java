package com.jk.explore.hashtableseparatechaininggenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveChainedHashTableDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void lookingAlongEveryShelf() {
        prints("  1,000 books in the order they arrived: finding one takes 500.5 comparisons on average");
        prints("  sorting them helps, but then every new book has to be squeezed into its place");
    }

    @Test
    void aSumThatNamesTheShelf() {
        prints("  \"Emma\": E is 69, m is 109, m is 109, a is 97");
        prints("  ((69 x 31 + 109) x 31 + 109) x 31 + 97 = 2,163,804");
        prints("  divided by 8 shelves, the remainder is 4: Emma goes on shelf 4");
        prints("  five books, each on the shelf its title gives:");
        prints("    shelf 0: Ulysses");
        prints("    shelf 2: Dracula");
        prints("    shelf 4: Emma");
        prints("    shelf 6: Middlemarch");
        prints("    shelf 7: Persuasion");
    }

    @Test
    void twoBooksOneShelf() {
        prints("  Ivanhoe gives shelf 4 too, so the two make a chain: Ivanhoe -> Emma");
        prints("  get(Emma) = Austen: 2 comparisons, 2 calls deep, because Ivanhoe is looked at first");
        prints("  get(Walden) = null: 0 comparisons, because its shelf is empty");
    }

    @Test
    void moreShelves() {
        prints("  a seventh book would be more than 3 for every 4 shelves, so there are now 16 shelves");
        prints("  every title is divided by 16 instead of 8, and 6 books are put in place again:");
        prints("    shelf 0: Ulysses");
        prints("    shelf 4: Ivanhoe");
        prints("    shelf 7: Persuasion");
        prints("    shelf 10: Dracula");
        prints("    shelf 12: Emma");
        prints("    shelf 14: Middlemarch");
        prints("    shelf 15: Beloved");
        prints("  Emma and Ivanhoe are no longer together");
    }

    @Test
    void changedAndTakenAway() {
        prints("  put(Emma, Jane Austen) replaces Austen, and there are still 7 books");
        prints("  remove(Dracula) = Stoker, and 6 are left");
        prints("  get(Dracula) = null");
    }

    @Test
    void anyKeyWithAHashCode() {
        prints("  GenericRecursiveChainedHashTable<Edition, String>: where is the 1815 Emma? basement");
        prints("  that was a new Edition object, found because equal records have equal hash codes");
        prints("  a class with equals but no hashCode would send equal keys to different shelves");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  get among 1,000 ordinary titles: best 1, average 1.4, worst 3 comparisons");
        prints("  get among 1,024 titles chosen to have one hash: best 1, average 512.5, worst 1,024 comparisons");
        prints("  \"Aa\" and \"BB\" have the same hash, so any mixture of them does too: one chain of 1,024");
        prints("  get, put and remove: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely");
        prints("  call stack: one call for each node, so 3 deep in the fair table and 1,024 in the unlucky one");
        prints("  space: O(n), with 2,048 shelves for 1,000 books");
        prints("  already in Java: java.util.HashMap, which turns a long chain into a balanced tree");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Looking along every shelf",
            "A sum that names the shelf",
            "Two books, one shelf",
            "More shelves",
            "Changed and taken away",
            "Any key with a hash code",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
