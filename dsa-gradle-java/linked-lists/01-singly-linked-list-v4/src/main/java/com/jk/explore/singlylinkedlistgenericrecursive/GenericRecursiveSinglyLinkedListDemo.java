package com.jk.explore.singlylinkedlistgenericrecursive;

/** Follows a treasure hunt: each clue says where the next one is, and the organiser changes the route. */
public final class GenericRecursiveSinglyLinkedListDemo {

    private GenericRecursiveSinglyLinkedListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static Clue clue(String place, int metres) {
        return new Clue(place, metres);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A route that keeps changing");
        out.add("  the clues are at the oak, the bridge and the barn, in that order");
        out.add("  in an array, a new first clue shifts all 3; in a route of 1,000 clues, all 1,000");

        out.heading("Each clue points at the next");
        GenericRecursiveSinglyLinkedList<Clue> hunt = new GenericRecursiveSinglyLinkedList<>();
        hunt.insertAtEnd(clue("oak", 40));
        hunt.insertAtEnd(clue("bridge", 120));
        hunt.insertAtEnd(clue("barn", 75));
        out.add("  " + hunt.display());
        out.add("  the list itself keeps only the first pointer, head, to " + hunt.head().data());
        hunt.steps().reset();
        out.add("  count() = " + hunt.count() + ": " + hunt.steps().steps() + " steps" + ", depth " + hunt.steps().maxDepth() + ": one node, plus the count of the rest");

        out.heading("A new place to start");
        hunt.steps().reset();
        hunt.insertAtBeginning(clue("gate", 10));
        out.add("  insertAtBeginning(gate): " + hunt.steps().pointerChanges() + " pointers set, " + hunt.steps().steps() + " steps, nothing shifted");
        hunt.steps().reset();
        hunt.insertAtPosition(2, clue("well", 60));
        out.add("  insertAtPosition(2, well): " + "steps along " + hunt.steps().steps() + ", then " + hunt.steps().pointerChanges() + " pointers set");
        out.add("  " + hunt);

        out.heading("Where is the barn?");
        hunt.steps().reset();
        out.add("  search(barn) = " + hunt.search(clue("barn", 75)) + ": " + hunt.steps().compares() + " comparisons" + ", depth " + hunt.steps().maxDepth());
        hunt.steps().reset();
        out.add("  search(pond) = " + hunt.search(clue("pond", 5)) + ": " + hunt.steps().compares() + " comparisons, every node");

        out.heading("Clues taken away");
        hunt.steps().reset();
        hunt.deleteByKey(clue("bridge", 120));
        out.add("  deleteByKey(bridge): the well now points past it, " + hunt.steps().pointerChanges() + " pointer changed");
        hunt.steps().reset();
        out.add("  deleteAtBeginning() = " + hunt.deleteAtBeginning() + ": " + hunt.steps().steps() + " steps");
        hunt.steps().reset();
        out.add("  deleteAtEnd() = " + hunt.deleteAtEnd() + ": " + hunt.steps().steps() + " steps to reach the node before it");
        out.add("  " + hunt);

        out.heading("The hunt in reverse");
        hunt.insertAtEnd(clue("barn", 75));
        hunt.reverse();
        out.add("  every pointer turned round: " + hunt);
        while (!hunt.isEmpty()) {
            hunt.deleteAtBeginning();
        }
        try {
            hunt.deleteAtBeginning();
            throw new AssertionError("an empty list gave a clue");
        } catch (IllegalStateException e) {
            out.add("  and when every clue is gone: " + e.getMessage());
        }

        out.heading("One list, any type");
        GenericRecursiveSinglyLinkedList<Integer> metres = new GenericRecursiveSinglyLinkedList<>();
        metres.insertAtEnd(10);
        metres.insertAtEnd(60);
        metres.insertAtEnd(75);
        out.add("  GenericRecursiveSinglyLinkedList<Integer> for the distances: " + metres);
        out.add("  adding a String to it does not compile; search and deleteByKey call equals");

        out.heading("How deep the calls go");
        GenericRecursiveSinglyLinkedList<Integer> deep = new GenericRecursiveSinglyLinkedList<>();
        for (int i = 0; i < 1_000_000; i++) {
            deep.insertAtBeginning(i);
        }
        try {
            deep.count();
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  counting a list of 1,000,000: StackOverflowError, one waiting call for each node");
        }
        out.add("  a loop needs one pointer for any length, so long lists are walked with loops");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveSinglyLinkedList<Integer> big = new GenericRecursiveSinglyLinkedList<>();
        for (int i = n - 1; i >= 0; i--) {
            big.insertAtBeginning(i);
        }
        long[] search = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.search(i);
            search[i] = big.steps().compares();
        }
        out.add("  insert or delete at the beginning: 1 step in the best, average and worst case");
        out.add("  search among 1,000: " + Costs.bestAverageWorst(search) + " comparisons");
        out.add("  insert or delete at the end: the whole walk, O(n), every time");
        out.add("  space: one node and one pointer for each element, O(n); and O(n) of call stack for each walk");
        out.add("  already in Java: java.util.LinkedList, which links both ways");
        return out.text();
    }
}
