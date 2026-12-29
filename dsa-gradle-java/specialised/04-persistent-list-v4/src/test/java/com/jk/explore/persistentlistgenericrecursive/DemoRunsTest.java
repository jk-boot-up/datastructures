package com.jk.explore.persistentlistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursivePersistentListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void goingBackToYesterday() {
        prints("  a letter is changed again and again, and we want to be able to go back to every earlier state");
        prints("  a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines");
    }

    @Test
    void aListThatNeverChanges() {
        prints("  so never change a list, but make a new one that uses as much as it can of the old one");
        prints("  first:  Dear Ben, / how are you? / Yours, Ann");
    }

    @Test
    void oneMoreLineAtTheFront() {
        prints("  second: Monday / Dear Ben, / how are you? / Yours, Ann");
        prints("  1 new node leads to the old first one: 1 made, 3 shared");
        prints("  first:  Dear Ben, / how are you? / Yours, Ann");
        prints("  it does not even know that there is one more node in front of it");
    }

    @Test
    void changingALine() {
        prints("  third:  Monday / Dear Ben, / come to tea! / Yours, Ann");
        prints("  the new line needs a new node, and the node before it must lead to the new one, so it is made again too");
        prints("  and so on up to the front: 3 made, 1 shared, the one behind the change");
    }

    @Test
    void takingALineOutAndPuttingOneIn() {
        prints("  fourth: Dear Ben, / come to tea! / Yours, Ann");
        prints("  the first line is taken out: 0 made, all others shared");
        prints("  fifth:  Dear Ben, / come to tea! / Bring Cat! / Yours, Ann");
        prints("  one more line at place 2: 3 made, 1 shared");
    }

    @Test
    void everythingIsStillThere() {
        prints("  first:  Dear Ben, / how are you? / Yours, Ann");
        prints("  second: Monday / Dear Ben, / how are you? / Yours, Ann");
        prints("  third:  Monday / Dear Ben, / come to tea! / Yours, Ann");
        prints("  to undo a change is just to take the list before it, and that takes no time at all");
        prints("  a node that no list needs any more is removed by Java on its own");
    }

    @Test
    void anyTypeOfValue() {
        prints("  GenericRecursivePersistentList<Line>: Hello! by Ben, then Hello you! by Cat");
    }

    @Test
    void howDeepTheCallsGo() {
        prints("  changing the last of 1,000,000 lines: StackOverflowError, one waiting call for each node");
        prints("  a loop has no such limit, so long lists are changed with loops");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 lines, and each is changed once: best 1, average 500.5, worst 1,000 nodes made");
        prints("  a full copy would make 1,000 each time, so a change near the front is nearly free");
        prints("  withFirst and withoutFirst: always O(1)");
        prints("  get, with, withInserted and without: best O(1) at the front, average and worst O(n)");
        prints("  space: O(n) for the first list, and for each change only the nodes that it makes");
        prints("  and O(n) of call stack while a node at the end is changed");
        prints("  already in Java: nothing; List.of never changes either, but each new list is a full copy");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Going back to yesterday",
            "A list that never changes",
            "One more line at the front",
            "Changing a line",
            "Taking a line out, and putting one in",
            "Everything is still there",
            "Any type of value",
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
