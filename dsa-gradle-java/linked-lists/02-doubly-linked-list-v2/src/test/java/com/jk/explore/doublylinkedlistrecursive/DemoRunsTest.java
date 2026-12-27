package com.jk.explore.doublylinkedlistrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveDoublyLinkedListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aViewerThatCanOnlyGoForwards() {
        prints("  beach, harbour, blurry, sunset: next is one step");
        prints("  with next pointers only, previous means walking again from the first photo");
    }

    @Test
    void aPointerEachWay() {
        prints("  head -> beach <-> harbour <-> blurry <-> sunset <- tail");
        prints("  showing beach; next is harbour; previous is beach again: 1 step each");
        prints("  from the last photo back: tail -> sunset <-> blurry <-> harbour <-> beach <- head");
    }

    @Test
    void theBadPhotoGoes() {
        prints("  deleteByKey(blurry): 3 comparisons, then 2 pointers changed: harbour and sunset now point at each other");
        prints("  deleteAtEnd() = sunset: 0 steps, because tail knows the node before it");
        prints("  [beach <-> harbour]");
    }

    @Test
    void photosAddedAnywhere() {
        prints("  insertAtPosition(2, lunch): 4 pointers set, two of them in the neighbours");
        prints("  [airport <-> beach <-> lunch <-> harbour]");
        prints("  search(lunch) = 2, search(blurry) = -1");
        prints("  newest first, with every pair of pointers swapped: [harbour <-> lunch <-> beach <-> airport]");
    }

    @Test
    void theLastPhoto() {
        prints("  one photo is both head and tail: [airport]");
        prints("  deleteAtEnd() on an empty album: underflow: the list is empty");
    }

    @Test
    void howDeepTheCallsGo() {
        prints("  counting a list of 1,000,000: StackOverflowError, one waiting call for each node");
        prints("  inserting and deleting at the ends makes no recursive calls, so those still work");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  insert or delete at either end: 1 step in the best, average and worst case");
        prints("  search, and delete by key, among 1,000: best 1, average 500.5, worst 1,000 comparisons");
        prints("  space: two pointers for each element instead of one, O(n); and O(n) of call stack for each walk");
        prints("  already in Java: java.util.LinkedList");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A viewer that can only go forwards",
            "A pointer each way",
            "The bad photo goes",
            "Photos added anywhere",
            "The last photo",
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
