package com.jk.explore.stackgeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericStackDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void anEditorThatUndoesTheWrongThing() {
        prints("  edits so far: type ( at 0, type a at 1, bold at 1, type ] at 2");
        prints("  taking the oldest edit first would undo \"type ( at 0\"");
        prints("  undo has to take back the newest edit first: \"type ] at 2\"");
    }

    @Test
    void keepingTheEditsOnAStack() {
        prints("  an empty stack: top = -1, capacity 5");
        prints("  after 4 pushes: [type ( at 0, type a at 1, bold at 1, type ] at 2 <- top]");
        prints("  top = 3: the index of the newest edit; 1 step for each push");
    }

    @Test
    void undoAndUndoAgain() {
        prints("  pop() = type ] at 2: 1 step, top is now 2");
        prints("  peek() = type a at 1: 1 step, and nothing is removed");
        prints("  undo stack: [type ( at 0, type a at 1 <- top]");
    }

    @Test
    void changingYourMindRedo() {
        prints("  each undone edit was pushed on a second stack: [type ] at 2, bold at 1 <- top]");
        prints("  redo pops it there and pushes it back here: [type ( at 0, type a at 1, bold at 1 <- top]");
    }

    @Test
    void nothingLeftToUndoAndNoRoomForMore() {
        prints("  pop() on an empty stack: underflow: the stack is empty");
        prints("  push() on a full stack: overflow: the stack is full (5 of 5)");
    }

    @Test
    void areTheBracketsInTheDocumentRight() {
        prints("  (a[1] + b) balanced: true");
        prints("  (a] balanced: false");
        prints("  ((a) balanced: false");
        prints("  a) balanced: false");
        prints("  the last bracket opened must be the first one closed: a stack again");
    }

    @Test
    void oneStackAnyType() {
        prints("  the editor used GenericStack<Edit>; the bracket checker used GenericStack<Character>");
        prints("  pushing a String on a GenericStack<Edit> does not compile: the mistake never runs");
        prints("  each char is boxed: the stack holds a reference to a Character object, not the char itself");
        prints("  search(new Edit(\"bold\", 1)) = 1: a different object, but equal, so equals finds it");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  with up to 1,000 edits on the stack");
        prints("  push: best 1, average 1.0, worst 1 step");
        prints("  pop: best 1, average 1.0, worst 1 step");
        prints("  search: best 1, average 500.5, worst 1,000 steps; a stack is not made for searching");
        prints("  space: one array of the capacity, O(n), whether the stack is full or empty");
        prints("  already in Java: java.util.ArrayDeque, with push, pop and peek");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"An editor that undoes the wrong thing",
            "Keeping the edits on a stack",
            "Undo, and undo again",
            "Changing your mind: redo",
            "Nothing left to undo, and no room for more",
            "Are the brackets in the document right?",
            "One stack, any type",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
