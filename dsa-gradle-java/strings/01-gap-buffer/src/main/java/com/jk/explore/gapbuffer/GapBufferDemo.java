package com.jk.explore.gapbuffer;

/** Follows somebody who types a letter in a text editor, and then changes it. */
public final class GapBufferDemo {

    private GapBufferDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The array as it is in memory, with a dot for each free place. */
    private static String shape(GapBuffer page) {
        String text = page.text();
        return "[" + text.substring(0, page.cursor()) + ".".repeat(page.capacity() - page.length()) + text.substring(page.cursor()) + "]";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Typing in the middle of a text");
        out.add("  a text is a row of letters, and in a plain array, a new letter in the middle pushes all later ones on");
        out.add("  in the middle of a text of 10,000 letters, that is 5,000 moves for every key that is pressed");

        out.heading("A gap at the cursor");
        GapBuffer page = new GapBuffer(12);
        page.type("Dear An,");
        out.add("  the trick: keep the free places where the cursor is, shown as dots here");
        out.add("  " + shape(page) + "  8 letters, 4 free places");

        out.heading("The cursor moves");
        page.steps().reset();
        page.moveTo(7);
        out.add("  an n is missing, so the cursor goes one place back, and the comma jumps over the gap: " + page.steps().moves() + " move");
        out.add("  " + shape(page));
        page.steps().reset();
        page.type('n');
        out.add("  the n goes into the gap: " + page.steps().moves() + " moves");
        out.add("  " + shape(page));

        out.heading("Deleting makes the gap larger");
        page.steps().reset();
        page.moveTo(4);
        out.add("  the cursor goes behind the first word: " + page.steps().moves() + " moves");
        out.add("  " + shape(page));
        page.steps().reset();
        for (int i = 0; i < 4; i++) {
            page.deleteBefore();
        }
        out.add("  the word is deleted, and the gap just begins earlier: " + page.steps().moves() + " moves");
        out.add("  " + shape(page));
        page.type("Hello");
        out.add("  another word is typed");
        out.add("  " + shape(page));

        out.heading("The gap is full");
        page.steps().reset();
        page.type(" dear");
        out.add("  five more letters, but only 2 free places: the array is doubled, and " + page.steps().moves() + " letters are copied once");
        out.add("  " + shape(page));
        out.add("  the text is: " + page.text());

        out.heading("Good days and bad days");
        int n = 1000;
        GapBuffer book = new GapBuffer(16_384);
        for (int i = 0; i < 10 * n; i++) {
            book.type((char) ('a' + i % 26));
        }
        book.steps().reset();
        book.moveTo(5 * n);
        out.add("  a text of 10,000 letters: a jump to the middle takes " + Costs.number(book.steps().moves()) + " moves, once");
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            book.steps().reset();
            book.type('x');
            costs[i] = book.steps().moves();
        }
        out.add("  1,000 letters typed there, one after another: " + Costs.bestAverageWorst(costs) + " moves");
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            book.steps().reset();
            book.moveTo(11 * order[i]);
            book.type('x');
            costs[i] = book.steps().moves();
        }
        out.add("  1,000 letters, each typed at quite another place: " + Costs.bestAverageWorst(costs) + " moves");
        out.add("  type: O(1) on average, O(n) when the gap is full; deleteBefore, deleteAfter and charAt: O(1)");
        out.add("  moveTo: best O(1), average and worst O(n), but a cursor mostly stays close to where it was");
        out.add("  space: O(n), the text and the gap, and never more than twice the longest text so far");
        out.add("  already in Java: javax.swing.text.GapContent, for the text fields of Swing");
        return out.text();
    }
}
