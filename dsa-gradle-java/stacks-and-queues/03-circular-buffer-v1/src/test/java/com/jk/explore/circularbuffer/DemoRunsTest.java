package com.jk.explore.circularbuffer;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = CircularBufferDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aMemoryCardThatFillsUp() {
        prints("  one clip a second is 3,600 clips an hour, and nearly all are never watched");
        prints("  keeping only the last 60 by shifting an array: 212,400 shifts an hour");
    }

    @Test
    void joiningTheEndToTheBeginning() {
        prints("  five clips in five places: | 8:01 | 8:02 | 8:03 | 8:04 | 8:05 |");
        prints("  head = 0 (the oldest), and the next write goes to (0 + 5) % 5 = 0");
    }

    @Test
    void oneMoreClipThanThereIsRoomFor() {
        prints("  write(8:06) replaces 8:01: 1 step, 0 shifts");
        prints("  write(8:07) replaces 8:02");
        prints("  in memory: | 8:06 | 8:07 | 8:03 | 8:04 | 8:05 |");
        prints("  in order:  [8:03, 8:04, 8:05, 8:06, 8:07], starting at head = 2");
    }

    @Test
    void aBumpInTheRoad() {
        prints("  what happened just before? get(4) = 8:07");
        prints("  and first? get(0) = 8:03, at index (2 + 0) % 5");
    }

    @Test
    void savingTheClips() {
        prints("  read() takes the oldest first: 8:03 8:04 8:05 8:06 8:07");
        prints("  read() again: underflow: the buffer is empty");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 writes into 100 places");
        prints("  write: best 1, average 1.0, worst 1 step");
        prints("  get: best 1, average 1.0, worst 1 step");
        prints("  space: the 100 places it began with, O(capacity), however much is written");
        prints("  already in Java: no such class in java.util; ArrayDeque wraps round the same way inside, but grows");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A memory card that fills up",
            "Joining the end to the beginning",
            "One more clip than there is room for",
            "A bump in the road",
            "Saving the clips",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
