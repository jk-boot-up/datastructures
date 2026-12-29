package com.jk.explore.suffixarray;

/** Follows a reader who looks for phrases in a book, wherever they begin. */
public final class SuffixArrayDemo {

    private static final String[] WORDS = {"sea", "sun", "sand", "ship", "shell", "shark", "storm", "salt"};

    private SuffixArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String places(int[] places) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < places.length; i++) {
            out.append(i > 0 ? " and " : "").append(places[i]);
        }
        return out.toString();
    }

    /** A book of 1,000 words about the sea, with one treasure in it. */
    private static String book() {
        int[] order = Mixed.order(1000);
        StringBuilder text = new StringBuilder();
        for (int i = 0; i < 1000; i++) {
            text.append(i == 777 ? "treasure" : WORDS[order[i] % 8]).append(' ');
        }
        return text.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A phrase can begin anywhere");
        out.add("  a reader looks for a phrase in a book, and it can begin at any letter, also in the middle of a word");
        out.add("  without help, the whole book has to be read, for every phrase again");

        out.heading("All endings of a text");
        String text = "banana";
        out.add("  take the text " + text + "; it has " + text.length() + " endings, one from each letter on:");
        for (int i = 0; i < text.length(); i++) {
            out.add("    " + i + " " + text.substring(i));
        }
        out.add("  every phrase in the text is the beginning of one of them");

        out.heading("Sorted as in a dictionary");
        SuffixArray endings = new SuffixArray(text);
        for (int rank = 0; rank < endings.size(); rank++) {
            out.add("    " + endings.start(rank) + " " + endings.ending(rank));
        }
        out.add("  only the numbers are stored, not the endings: " + endings.start(0) + " " + endings.start(1) + " " + endings.start(2) + " "
                + endings.start(3) + " " + endings.start(4) + " " + endings.start(5));

        out.heading("Finding a phrase");
        endings.steps().reset();
        out.add("  where is an? open the list in the middle, and go on in the half where it must be, as with a dictionary");
        out.add("  all endings that begin with it stand together: it is at " + places(endings.find("an")) + ", after " + endings.steps().looks() + " looks");
        out.add("  nan is there " + endings.count("nan") + " time, and nab " + endings.count("nab") + " times");

        out.heading("What is there twice");
        out.add("  endings that begin alike are neighbours, so compare each one with the next");
        out.add("  the longest phrase that is there twice: " + endings.longestRepeated());

        out.heading("Good days and bad days");
        String book = book();
        SuffixArray big = new SuffixArray(book);
        big.steps().reset();
        int place = big.find("treasure")[0];
        out.add("  a book with " + Costs.number(book.length()) + " letters: treasure is at " + Costs.number(place) + ", after " + big.steps().looks()
                + " looks, and reading up to it takes " + Costs.number(place));
        long[] costs = new long[1000];
        for (int i = 0; i < 1000; i++) {
            big.steps().reset();
            big.find(book.substring(4 * i, 4 * i + 20));
            costs[i] = big.steps().looks();
        }
        out.add("  1,000 other phrases of 20 letters: " + Costs.bestAverageWorst(costs) + " looks");
        out.add("  count and find: O(m log n), for a phrase of m letters in a text of n, at best and at worst");
        out.add("  to sort the endings once: O(n log n) comparisons, and slow when long parts of the text are alike");
        out.add("  space: O(n), one number for each letter of the text");
        out.add("  the price: when the text changes, the endings have to be sorted again");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
