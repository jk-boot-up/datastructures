package com.jk.explore.stackgeneric;

/**
 * Follows one document in a text editor: typing, undoing, redoing, and checking its brackets.
 * Each thing the editor needs leads to the next stack operation, and the step counts are measured.
 */
public final class GenericStackDemo {

    private GenericStackDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static final Edit[] EDITS = {new Edit("type (", 0), new Edit("type a", 1), new Edit("bold", 1), new Edit("type ]", 2)};

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("An editor that undoes the wrong thing");
        out.add("  edits so far: " + EDITS[0] + ", " + EDITS[1] + ", " + EDITS[2] + ", " + EDITS[3]);
        out.add("  taking the oldest edit first would undo \"" + EDITS[0] + "\"");
        out.add("  undo has to take back the newest edit first: \"" + EDITS[3] + "\"");

        out.heading("Keeping the edits on a stack");
        GenericStack<Edit> undo = new GenericStack<>(5);
        out.add("  an empty stack: top = " + undo.top() + ", capacity " + undo.capacity());
        for (int i = 0; i < EDITS.length; i++) {
            undo.push(EDITS[i]);
        }
        out.add("  after 4 pushes: " + undo);
        out.add("  top = " + undo.top() + ": the index of the newest edit; 1 step for each push");

        out.heading("Undo, and undo again");
        GenericStack<Edit> redo = new GenericStack<>(5);
        undo.steps().reset();
        Edit taken = undo.pop();
        redo.push(taken);
        out.add("  pop() = " + taken + ": " + undo.steps().steps() + " step, top is now " + undo.top());
        redo.push(undo.pop());
        undo.steps().reset();
        out.add("  peek() = " + undo.peek() + ": " + undo.steps().steps() + " step, and nothing is removed");
        out.add("  undo stack: " + undo);

        out.heading("Changing your mind: redo");
        out.add("  each undone edit was pushed on a second stack: " + redo);
        undo.push(redo.pop());
        out.add("  redo pops it there and pushes it back here: " + undo);

        out.heading("Nothing left to undo, and no room for more");
        while (!undo.isEmpty()) {
            undo.pop();
        }
        try {
            undo.pop();
            throw new AssertionError("an empty stack gave an element");
        } catch (IllegalStateException e) {
            out.add("  pop() on an empty stack: " + e.getMessage());
        }
        for (int i = 0; i < undo.capacity(); i++) {
            undo.push(new Edit("type x", i));
        }
        try {
            undo.push(new Edit("type y", 5));
            throw new AssertionError("a full stack took an element");
        } catch (IllegalStateException e) {
            out.add("  push() on a full stack: " + e.getMessage());
        }

        out.heading("Are the brackets in the document right?");
        String[] texts = {"(a[1] + b)", "(a]", "((a)", "a)"};
        for (int i = 0; i < texts.length; i++) {
            out.add("  " + texts[i] + " balanced: " + Brackets.balanced(texts[i]));
        }
        out.add("  the last bracket opened must be the first one closed: a stack again");

        out.heading("One stack, any type");
        out.add("  the editor used GenericStack<Edit>; the bracket checker used GenericStack<Character>");
        out.add("  pushing a String on a GenericStack<Edit> does not compile: the mistake never runs");
        out.add("  each char is boxed: the stack holds a reference to a Character object, not the char itself");
        GenericStack<Edit> found = new GenericStack<>(3);
        found.push(EDITS[2]);
        found.push(EDITS[1]);
        out.add("  search(new Edit(\"bold\", 1)) = " + found.search(new Edit("bold", 1))
                + ": a different object, but equal, so equals finds it");

        out.heading("Good days and bad days");
        int n = 1000;
        long[] push = new long[n];
        long[] pop = new long[n];
        long[] search = new long[n];
        GenericStack<Integer> big = new GenericStack<>(n);
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.push(i);
            push[i] = big.steps().steps();
        }
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.search(i);
            search[i] = big.steps().steps();
        }
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.pop();
            pop[i] = big.steps().steps();
        }
        out.add("  with up to 1,000 edits on the stack");
        out.add("  push: " + Costs.bestAverageWorst(push) + " step");
        out.add("  pop: " + Costs.bestAverageWorst(pop) + " step");
        out.add("  search: " + Costs.bestAverageWorst(search) + " steps; a stack is not made for searching");
        out.add("  space: one array of the capacity, O(n), whether the stack is full or empty");
        out.add("  already in Java: java.util.ArrayDeque, with push, pop and peek");
        return out.text();
    }
}
