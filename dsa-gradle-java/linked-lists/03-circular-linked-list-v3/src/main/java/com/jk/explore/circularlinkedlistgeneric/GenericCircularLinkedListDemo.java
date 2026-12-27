package com.jk.explore.circularlinkedlistgeneric;

/** Follows a board game from the first turn to the last player left, round and round the table. */
public final class GenericCircularLinkedListDemo {

    private GenericCircularLinkedListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static Player player(String name, int score) {
        return new Player(name, score);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("After the last player");
        out.add("  Ann, Ben, Cat, Dan; and after Dan it is Ann's turn again");
        out.add("  a straight list ends at Dan: every turn needs a check for null, and a jump back to the start");

        out.heading("Joining the two ends");
        GenericCircularLinkedList<Player> table = new GenericCircularLinkedList<>();
        table.insertAtEnd(player("Ann", 7));
        out.add("  a table for one points back at itself: " + table);
        table.insertAtEnd(player("Ben", 4));
        table.insertAtEnd(player("Cat", 9));
        table.insertAtEnd(player("Dan", 6));
        out.add("  " + table.display());
        out.add("  the list keeps one pointer, last = " + table.last().data() + "; the first is one step on, last.next = " + table.first().data());
        StringBuilder turns = new StringBuilder();
        Node<Player> turn = table.first();
        for (int i = 0; i < 6; i++) {
            turns.append(i > 0 ? ", " : "").append(turn.data());
            turn = turn.next();
        }
        out.add("  six turns: " + turns + ": 1 step each, and nothing special happens after Dan");

        out.heading("Joining and leaving the game");
        table.steps().reset();
        table.insertAtEnd(player("Eve", 0));
        out.add("  insertAtEnd(Eve): " + table.steps().steps() + " steps, " + table.steps().pointerChanges() + " pointers set");
        table.insertAtPosition(2, player("Fay", 3));
        table.steps().reset();
        table.deleteByKey(player("Ann", 7));
        out.add("  Fay sits down at position 2, and Ann leaves: " + table.steps().pointerChanges() + " pointer changed");
        out.add("  " + table);
        table.steps().reset();
        out.add("  search(Dan) = " + table.search(player("Dan", 6)) + ": that many turns to wait, " + table.steps().compares()
                + " comparisons" + "");
        table.steps().reset();
        out.add("  search(Ann) = " + table.search(player("Ann", 7)) + ": one whole lap, " + table.steps().compares() + " comparisons");

        out.heading("Going home");
        table.steps().reset();
        out.add("  deleteAtBeginning() = " + table.deleteAtBeginning() + ": " + table.steps().steps() + " steps");
        table.steps().reset();
        out.add("  deleteAtEnd() = " + table.deleteAtEnd() + ": " + table.steps().steps() + " steps round to the node before it");
        while (!table.isEmpty()) {
            table.deleteAtBeginning();
        }
        try {
            table.deleteAtBeginning();
            throw new AssertionError("an empty table gave a player");
        } catch (IllegalStateException e) {
            out.add("  when nobody is left: " + e.getMessage());
        }

        out.heading("Last one standing");
        GenericCircularLinkedList<Player> game = new GenericCircularLinkedList<>();
        String[] names = {"Ann", "Ben", "Cat", "Dan", "Eve"};
        for (int i = 0; i < names.length; i++) {
            game.insertAtEnd(player(names[i], 0));
        }
        out.add("  five players, and every third one is out: " + game);
        game.steps().reset();
        out.add("  " + game.countOut(3) + ", after " + game.steps().steps() + " steps round the table");

        out.heading("One list, any type");
        GenericCircularLinkedList<Character> lights = new GenericCircularLinkedList<>();
        lights.insertAtEnd('R');
        lights.insertAtEnd('G');
        lights.insertAtEnd('Y');
        out.add("  GenericCircularLinkedList<Character> for a traffic light: " + lights);
        out.add("  adding a Player to it does not compile; search and deleteByKey call equals");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericCircularLinkedList<Integer> big = new GenericCircularLinkedList<>();
        for (int i = 0; i < n; i++) {
            big.insertAtEnd(i);
        }
        long[] search = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.search(i);
            search[i] = big.steps().compares();
        }
        out.add("  next turn, insert at either end, delete at the beginning: 1 step in every case");
        out.add("  search, and delete by key, among 1,000: " + Costs.bestAverageWorst(search) + " comparisons");
        out.add("  delete at the end: a whole lap to find the node before the last, O(n), every time");
        out.add("  space: one node and one pointer for each element, O(n)");
        out.add("  already in Java: nothing circular in java.util; games usually keep an index and use % size");
        return out.text();
    }
}
