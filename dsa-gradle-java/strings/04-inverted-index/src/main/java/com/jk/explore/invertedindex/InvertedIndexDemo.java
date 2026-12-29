package com.jk.explore.invertedindex;

/** Follows a program that makes the index at the back of a small cookbook. */
public final class InvertedIndexDemo {

    private InvertedIndexDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String pages(Entry entry) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < entry.count(); i++) {
            out.append(i > 0 ? ", " : "").append(entry.page(i));
        }
        return out.toString();
    }

    private static String pages(int[] pages) {
        StringBuilder out = new StringBuilder();
        for (int page : pages) {
            out.append(out.length() > 0 ? ", " : "").append(page);
        }
        return out.length() == 0 ? "none" : out.toString();
    }

    /** A made-up word for each number below 1,000: 407 is "eah". */
    private static String word(int n) {
        return "" + (char) ('a' + n / 100) + (char) ('a' + n / 10 % 10) + (char) ('a' + n % 10);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A cookbook without an index");
        String[] book = {"Apple pie with cream", "Pear and apple salad", "Pear pie", "Cream of tomato soup", "Apple soup with cream"};
        InvertedIndex index = new InvertedIndex();
        for (String page : book) {
            out.add("  page " + index.addPage(page) + ": " + page);
        }
        out.add("  I have apples; what can I cook? without help, I have to read the whole book");

        out.heading("The index at the back");
        out.add("  so go through the book once, and write down for each word on which pages it is");
        for (Entry entry : index.sorted()) {
            out.add("    " + entry.word() + " " + pages(entry));
        }
        out.add("  a book goes from the page to its words, and this goes from the word to its pages, so it is called inverted");

        out.heading("Looking up a word");
        out.add("  apple is on the pages " + pages(index.find("apple")));
        out.add("  banana? " + (index.find("banana") == null ? "it is nowhere in the book" : "yes"));
        out.add("  the words are in a hash table, so the right one is found at once");

        out.heading("Two words at once");
        index.steps().reset();
        out.add("  apples and cream: apple " + pages(index.find("apple")) + " and cream " + pages(index.find("cream")));
        out.add("  walk through both lists side by side, and always go on where the page is smaller");
        int[] both = index.pagesWithBoth("apple", "cream");
        out.add("  both words are on the pages " + pages(both) + ", found in " + index.steps().steps() + " steps");
        out.add("  pears and cream: " + pages(index.pagesWithBoth("pear", "cream")));

        out.heading("One more page");
        index.addPage("Pear cake with cream, cream, and more cream");
        out.add("  page 6 is about pear cake with cream, cream, and more cream");
        out.add("  6 goes to the end of each list, and only once: cream " + pages(index.find("cream")));
        out.add("  pears and cream: " + pages(index.pagesWithBoth("pear", "cream")));

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        InvertedIndex library = new InvertedIndex();
        for (int p = 0; p < n; p++) {
            StringBuilder page = new StringBuilder();
            for (int k = 0; k < 100; k++) {
                page.append(word(order[(7 * p + 131 * k + k * k) % n])).append(' ');
            }
            library.addPage(page.toString());
        }
        out.add("  a book with 1,000 pages and 100,000 words, " + Costs.number(library.words()) + " of them different");
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            library.steps().reset();
            library.find(word(i));
            costs[i] = library.steps().looks();
        }
        out.add("  each word looked up once: " + Costs.bestAverageWorst(costs) + " looks, and reading the book takes 100,000");
        for (int i = 0; i < n; i++) {
            library.steps().reset();
            library.pagesWithBoth(word(i), word((i + 1) % n));
            costs[i] = library.steps().steps();
        }
        out.add("  pages with two words: " + Costs.bestAverageWorst(costs) + " steps");
        out.add("  find: best and average O(1), worst O(w) for w words, when all are in the same bucket");
        out.add("  pagesWithBoth: O(a + b), for words on a and on b pages; addPage: O(1) on average for each word");
        out.add("  space: O(p), one number for each word on each page");
        out.add("  every search engine is built around such an index");
        out.add("  already in Java: nothing, but the library Lucene is made for it");
        return out.text();
    }
}
