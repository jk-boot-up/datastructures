package com.jk.explore.singlylinkedlistrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveSinglyLinkedListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aRouteThatKeepsChanging() {
        prints("  the clues are at the oak, the bridge and the barn, in that order");
        prints("  in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000");
    }

    @Test
    void eachCluePointsAtTheNext() {
        prints("  head -> oak -> bridge -> barn -> null");
        prints("  the list itself keeps only the first pointer, head, to oak");
        prints("  count() = 3: 3 steps, depth 3: one node, plus the count of the rest");
    }

    @Test
    void aNewPlaceToStart() {
        prints("  insertAtBeginning(gate): 2 pointers set, 0 steps, nothing shifted");
        prints("  insertAtPosition(2, well): steps along 2, then 2 pointers set");
        prints("  [gate -> oak -> well -> bridge -> barn -> null]");
    }

    @Test
    void whereIsTheBarn() {
        prints("  search(barn) = 4: 5 comparisons, depth 5");
        prints("  search(pond) = -1: 5 comparisons, every node");
    }

    @Test
    void cluesTakenAway() {
        prints("  deleteByKey(bridge): the well now points past it, 1 pointer changed");
        prints("  deleteAtBeginning() = gate: 0 steps");
        prints("  deleteAtEnd() = barn: 2 steps to reach the node before it");
        prints("  [oak -> well -> null]");
    }

    @Test
    void theHuntInReverse() {
        prints("  every pointer turned round: [barn -> well -> oak -> null]");
        prints("  and when every clue is gone: underflow: the list is empty");
    }

    @Test
    void howDeepTheCallsGo() {
        prints("  counting a list of 1,000,000: StackOverflowError, one waiting call for each node");
        prints("  a loop needs one pointer for any length, so long lists are walked with loops");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  insert or delete at the beginning: 1 step in the best, average and worst case");
        prints("  search among 1,000: best 1, average 500.5, worst 1,000 comparisons");
        prints("  insert or delete at the end: the whole walk, O(n), every time");
        prints("  space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk");
        prints("  already in Java: java.util.LinkedList, which links both ways");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A route that keeps changing",
            "Each clue points at the next",
            "A new place to start",
            "Where is the barn?",
            "Clues taken away",
            "The hunt in reverse",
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
