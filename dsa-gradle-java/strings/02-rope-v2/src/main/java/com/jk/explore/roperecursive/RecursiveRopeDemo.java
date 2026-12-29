package com.jk.explore.roperecursive;

/** Follows a writer who changes a sentence, and then a whole novel. */
public final class RecursiveRopeDemo {

    private RecursiveRopeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The pieces of the text with a bar between them. */
    private static String pieces(Node node) {
        return node.isPiece() ? node.text() : pieces(node.left) + "|" + pieces(node.right);
    }

    private static int height(Node node) {
        return node.isPiece() ? 0 : 1 + Math.max(height(node.left), height(node.right));
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A word is missing in a novel");
        out.add("  in one long row of letters, a new word on the first page pushes all letters of the novel on");
        out.add("  in a novel of 100,000 letters, that is 100,000 moves for one word");

        out.heading("A text in pieces");
        String typed = "The fox ran home at night.";
        RecursiveRope text = new RecursiveRope(typed);
        out.add("  " + pieces(text.top()));
        text.insert(4, "old ");
        out.add("  the fox is old, so cut the text at place 4, and put the new word between the two pieces:");
        out.add("  " + pieces(text.top()));
        out.add("  no letter has moved; a tree joins the " + text.pieces() + " pieces, and each joint knows how many letters are below it");

        out.heading("Finding a letter");
        text.steps().reset();
        out.add("  what is at place 8? below the top there are " + text.top().left.length + " letters on the left, places 0 to 7");
        char letter = text.charAt(8);
        out.add("  so go to the right, and there it is the first one: " + letter + ", after " + text.steps().steps() + " step");
        text.steps().reset();
        letter = text.charAt(5);
        out.add("  and place 5 is on the left, then on the right: " + letter + ", after " + text.steps().steps() + " steps");

        out.heading("Deleting a word");
        text.delete(16, 21);
        out.add("  the word home goes, from place 16 up to 21");
        out.add("  " + pieces(text.top()));
        out.add("  its piece is cut in two, and the word is just left out");
        out.add("  each piece is a window on a text that was typed once, and that is still there as it was:");
        out.add("  " + typed);

        out.heading("Never leaning to one side");
        String[] more = {" He", " slept", " until", " the", " sun", " came", " up", " again."};
        for (String word : more) {
            text.insert(text.length(), word);
        }
        out.add("  eight more words, each put in at the end");
        out.add("  " + text.text());
        out.add("  when one side of a joint has more than about two thirds of the pieces, they are hung anew, in halves");
        out.add("  " + text.pieces() + " pieces, and at most " + height(text.top()) + " steps to each of them");

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveRope novel = new RecursiveRope("It rains. ".repeat(100 * n / 10));
        novel.steps().reset();
        novel.charAt(50 * n);
        out.add("  a novel of 100,000 letters in one piece: a letter is found after " + novel.steps().steps() + " steps");
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            novel.insert(100 * order[i] + 5, "a new word ");
        }
        out.add("  1,000 times, a few words are put in, somewhere: now there are " + Costs.number(novel.length()) + " letters in "
                + Costs.number(novel.pieces()) + " pieces");
        long[] costs = new long[n];
        long deepest = 0;
        for (int i = 0; i < n; i++) {
            novel.steps().reset();
            novel.charAt(111 * i);
            costs[i] = novel.steps().steps();
            deepest = Math.max(deepest, novel.steps().maxDepth());
        }
        out.add("  letters all over the novel are found after: " + Costs.bestAverageWorst(costs) + " steps");
        out.add("  call stack: one call for each step and one for the piece, " + deepest + " deep at most, so it cannot overflow");
        out.add("  charAt: best O(1), average and worst O(log p) for p pieces, and in a plain text it is always O(1)");
        out.add("  insert: O(log p) on average, however long the text is, and O(p) when all pieces are hung anew");
        out.add("  delete: the same for each piece that is touched");
        out.add("  space: O(n + p), the letters that were typed, and two nodes for each piece");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
