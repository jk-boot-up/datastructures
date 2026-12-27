package com.jk.explore.hashtableseparatechaininggeneric;

/** Follows a small library that works out a book's shelf from its title instead of searching for it. */
public final class GenericChainedHashTableDemo {

    static final String[][] BOOKS = {{"Emma", "Austen"}, {"Dracula", "Stoker"}, {"Ulysses", "Joyce"},
        {"Persuasion", "Austen"}, {"Middlemarch", "Eliot"}, {"Ivanhoe", "Scott"}, {"Beloved", "Morrison"}};

    private GenericChainedHashTableDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The shelves that are not empty, one to a line. */
    private static void show(GenericChainedHashTable<String, String> library, Lines out) {
        for (int b = 0; b < library.capacity(); b++) {
            if (!library.chain(b).isEmpty()) {
                out.add("    shelf " + b + ": " + library.chain(b));
            }
        }
    }

    /** One of 1,024 different titles that all have the same hash: "Aa" and "BB" count the same. */
    static String unluckyTitle(int i) {
        StringBuilder s = new StringBuilder();
        for (int bit = 0; bit < 10; bit++) {
            s.append((i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        return s.toString();
    }

    /** What finding each of n books costs. */
    private static long[] costs(GenericChainedHashTable<String, String> library, String[] titles) {
        long[] costs = new long[titles.length];
        for (int i = 0; i < titles.length; i++) {
            library.put(titles[i], "someone");
        }
        for (int i = 0; i < titles.length; i++) {
            library.steps().reset();
            library.get(titles[i]);
            costs[i] = library.steps().compares();
        }
        return costs;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Looking along every shelf");
        out.add("  1,000 books in the order they arrived: finding one takes 500.5 comparisons on average");
        out.add("  sorting them helps, but then every new book has to be squeezed into its place");

        out.heading("A sum that names the shelf");
        GenericChainedHashTable<String, String> library = new GenericChainedHashTable<>();
        out.add("  \"Emma\": E is 69, m is 109, m is 109, a is 97");
        out.add("  ((69 x 31 + 109) x 31 + 109) x 31 + 97 = " + Costs.number("Emma".hashCode()));
        out.add("  divided by 8 shelves, the remainder is " + library.bucketOf("Emma") + ": Emma goes on shelf " + library.bucketOf("Emma"));
        for (int i = 0; i < 5; i++) {
            library.put(BOOKS[i][0], BOOKS[i][1]);
        }
        out.add("  five books, each on the shelf its title gives:");
        show(library, out);

        out.heading("Two books, one shelf");
        library.put(BOOKS[5][0], BOOKS[5][1]);
        out.add("  Ivanhoe gives shelf " + library.bucketOf("Ivanhoe") + " too, so the two make a chain: " + library.chain(4));
        library.steps().reset();
        out.add("  get(Emma) = " + library.get("Emma") + ": " + library.steps().compares() + " comparisons" + "" + ", because Ivanhoe is looked at first");
        library.steps().reset();
        out.add("  get(Walden) = " + library.get("Walden") + ": " + library.steps().compares() + " comparisons, because its shelf is empty");

        out.heading("More shelves");
        library.steps().reset();
        library.put(BOOKS[6][0], BOOKS[6][1]);
        out.add("  a seventh book would be more than 3 for every 4 shelves, so there are now " + library.capacity() + " shelves");
        out.add("  every title is divided by 16 instead of 8, and " + library.steps().moves() + " books are put in place again:");
        show(library, out);
        out.add("  Emma and Ivanhoe are no longer together");

        out.heading("Changed and taken away");
        out.add("  put(Emma, Jane Austen) replaces " + library.put("Emma", "Jane Austen") + ", and there are still " + library.size() + " books");
        out.add("  remove(Dracula) = " + library.remove("Dracula") + ", and " + library.size() + " are left");
        out.add("  get(Dracula) = " + library.get("Dracula"));

        out.heading("Any key with a hash code");
        GenericChainedHashTable<Edition, String> editions = new GenericChainedHashTable<>();
        editions.put(new Edition("Emma", 1815), "basement");
        editions.put(new Edition("Emma", 1996), "front desk");
        out.add("  GenericChainedHashTable<Edition, String>: where is the 1815 Emma? " + editions.get(new Edition("Emma", 1815)));
        out.add("  that was a new Edition object, found because equal records have equal hash codes");
        out.add("  a class with equals but no hashCode would send equal keys to different shelves");

        out.heading("Good days and bad days");
        String[] fair = new String[1000];
        for (int i = 0; i < fair.length; i++) {
            fair[i] = "book " + i;
        }
        String[] unlucky = new String[1024];
        for (int i = 0; i < unlucky.length; i++) {
            unlucky[i] = unluckyTitle(i);
        }
        GenericChainedHashTable<String, String> spread = new GenericChainedHashTable<>();
        GenericChainedHashTable<String, String> piled = new GenericChainedHashTable<>();
        out.add("  get among 1,000 ordinary titles: " + Costs.bestAverageWorst(costs(spread, fair)) + " comparisons");
        out.add("  get among 1,024 titles chosen to have one hash: " + Costs.bestAverageWorst(costs(piled, unlucky)) + " comparisons");
        out.add("  \"Aa\" and \"BB\" have the same hash, so any mixture of them does too: one chain of " + Costs.number(piled.longestChain()));
        out.add("  get, put and remove: O(1) on average, O(n) at worst; a put that has to grow costs O(n), but rarely");
        out.add("  space: O(n), with " + Costs.number(spread.capacity()) + " shelves for 1,000 books");
        out.add("  already in Java: java.util.HashMap, which turns a long chain into a balanced tree");
        return out.text();
    }
}
