package com.jk.explore.lrucachegeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericLruCacheDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void theLibraryIsFarAway() {
        prints("  every book is in the library, but fetching one takes a long walk");
        prints("  the desk is close, with room for only three: which three should be on it?");
        prints("  a book that was just read is likely to be read again, so the one unread for longest goes back");
    }

    @Test
    void threeBooksOnTheDesk() {
        prints("  read Emma: fetched from the library; newest to oldest: Emma");
        prints("  read Dracula: fetched from the library; newest to oldest: Dracula, Emma");
        prints("  read Ulysses: fetched from the library; newest to oldest: Ulysses, Dracula, Emma");
    }

    @Test
    void readingOneAgain() {
        prints("  read Emma: on the desk; newest to oldest: Emma, Ulysses, Dracula");
        prints("  Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front");
    }

    @Test
    void aFourthBook() {
        prints("  read Persuasion: fetched from the library, and Dracula goes back; newest to oldest: Persuasion, Emma, Ulysses");
        prints("  Emma stays because it was read again; Dracula had been left alone for longest");
        prints("  read Dracula: fetched from the library, and Ulysses goes back; newest to oldest: Dracula, Persuasion, Emma");
    }

    @Test
    void twoStructuresOneSetOfBooks() {
        prints("  a hash table alone finds a book in one step, but cannot say which is the oldest");
        prints("  a linked list alone knows the oldest, but has to be searched from one end");
        prints("  here every book is in both, so finding, moving and dropping it take a step each");
    }

    @Test
    void anyKeyAnyValue() {
        prints("  GenericLruCache<Integer, Book> with room for two: adding number 103 drops 102");
        prints("  number 101 is Emma, 474 pages");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 reads, mostly of two favourites, on a desk for 3: 748 found on the desk");
        prints("  1,000 reads, going round 4 books in order, on a desk for 3: 0 found on the desk");
        prints("  each book is dropped just before it is wanted again; on a desk for 4: 996");
        prints("  finding one of 1,000: best 1, average 1.3, worst 2 comparisons");
        prints("  get and put: O(1) on average, O(n) if every key has the same hash");
        prints("  space: O(capacity), three pointers for each entry, however many books the library has");
        prints("  already in Java: java.util.LinkedHashMap, with accessOrder set and removeEldestEntry overridden");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"The library is far away",
            "Three books on the desk",
            "Reading one again",
            "A fourth book",
            "Two structures, one set of books",
            "Any key, any value",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
