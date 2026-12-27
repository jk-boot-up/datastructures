package com.jk.explore.dynamicarraygenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveDynamicArrayDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aPlaylistWithAFixedLength() {
        prints("  a plain array of 4 songs is full after 4, and the fifth has nowhere to go");
        prints("  room for 10,000 songs would nearly always be empty");
    }

    @Test
    void songsAreAdded() {
        prints("  a new playlist: size 0, capacity 4");
        prints("  four songs: [Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Harbour (3:19)]");
        prints("  size 4, capacity 4: full");
    }

    @Test
    void theFifthSong() {
        prints("  append(Lanterns): a new array of 8, 4 songs copied, 1 written; the copying is one call per song");
        prints("  append(Fireflies): 0 copied, 1 written, because there is room again");
    }

    @Test
    void findingAndMovingSongs() {
        prints("  linearSearch(Harbour) = 3: 4 comparisons, depth 4");
        prints("  deleteAt(3) = Harbour (3:19): 2 shifts left");
        prints("  insertAt(0): 5 shifts right");
        prints("  [Harbour (3:19), Sunrise (3:00), Rainfall (3:35), Midnight (4:02), Lanterns (3:21), Fireflies (3:08)]");
    }

    @Test
    void songsAreTakenOff() {
        prints("  down to 2 songs in 8 places: only a quarter full, so the array halves to 4");
        prints("  deleteAtEnd() on an empty playlist: underflow: the array is empty");
    }

    @Test
    void oneDynamicArrayAnyType() {
        prints("  GenericRecursiveDynamicArray<Integer> for lengths in seconds: [180, 215]");
        prints("  appending a String to it does not compile; inside is an Object[], because Java cannot create new T[n]");
        prints("  search finds an equal Song, not only the same object, because it calls equals");
    }

    @Test
    void howDeepTheCallsGo() {
        prints("  copying one song per call works for a playlist, but not for a million songs: StackOverflowError");
        prints("  each waiting call keeps a frame, so copying n songs needs O(n) of call stack; a loop needs none");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  append, 1,025 times: best 1, average 3.0, worst 1,025 copies and writes");
        prints("  the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised");
        prints("  search: best 1, average 513.0, worst 1,025 comparisons");
        prints("  insert or delete at the beginning: every song shifts, O(n); at the end: none");
        prints("  space: O(n), with 1,025 songs in 2,048 places just after doubling: the most waste there is while growing");
        prints("  already in Java: java.util.ArrayList");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A playlist with a fixed length",
            "Songs are added",
            "The fifth song",
            "Finding and moving songs",
            "Songs are taken off",
            "One dynamic array, any type",
            "How deep the calls go",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
