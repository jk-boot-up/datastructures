package com.jk.explore.circularbuffergeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericCircularBufferDemo.run();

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
        prints("  five clips in five places: | 8:01@41 | 8:02@42 | 8:03@43 | 8:04@44 | 8:05@45 |");
        prints("  head = 0 (the oldest), and the next write goes to (0 + 5) % 5 = 0");
    }

    @Test
    void oneMoreClipThanThereIsRoomFor() {
        prints("  write(8:06@46) replaces 8:01@41: 1 step, 0 shifts");
        prints("  write(8:07@47) replaces 8:02@42");
        prints("  in memory: | 8:06@46 | 8:07@47 | 8:03@43 | 8:04@44 | 8:05@45 |");
        prints("  in order:  [8:03@43, 8:04@44, 8:05@45, 8:06@46, 8:07@47], starting at head = 2");
    }

    @Test
    void aBumpInTheRoad() {
        prints("  what happened just before? get(4) = 8:07@47");
        prints("  and first? get(0) = 8:03@43, at index (2 + 0) % 5");
    }

    @Test
    void savingTheClips() {
        prints("  read() takes the oldest first: 8:03@43 8:04@44 8:05@45 8:06@46 8:07@47");
        prints("  read() again: underflow: the buffer is empty");
    }

    @Test
    void oneBufferAnyType() {
        prints("  GenericCircularBuffer<Integer> keeps the last three speeds: [50, 51, 52]");
        prints("  write returns null when nothing was replaced, so null itself is not a useful element");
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
            "One buffer, any type",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
