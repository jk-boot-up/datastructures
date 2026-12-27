package com.jk.explore.lrucachegeneric;

/** Follows a small desk that has room for three books, and what happens when a fourth is fetched. */
public final class GenericLruCacheDemo {

    private GenericLruCacheDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static Book book(String title) {
        return new Book(title, 300);
    }

    /** Reads a book: from the desk if it is there, or else from the library, and says which. */
    private static void read(GenericLruCache<String, Book> desk, String title, Lines out) {
        if (desk.get(title) != null) {
            out.add("  read " + title + ": on the desk; newest to oldest: " + desk);
        } else {
            String back = desk.put(title, book(title));
            out.add("  read " + title + ": fetched from the library" + (back == null ? "" : ", and " + back + " goes back")
                    + "; newest to oldest: " + desk);
        }
    }

    /** How many of 1,000 reads found their book on a desk of the given size. */
    private static int hits(int room, boolean favourites) {
        GenericLruCache<String, Book> desk = new GenericLruCache<>(room);
        int hits = 0;
        for (int i = 0; i < 1000; i++) {
            String title = favourites
                    ? (i % 4 == 3 ? "new book " + i : "favourite " + i % 2)
                    : "part " + i % 4;
            if (desk.get(title) != null) {
                hits++;
            } else {
                desk.put(title, book(title));
            }
        }
        return hits;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("The library is far away");
        out.add("  every book is in the library, but fetching one takes a long walk");
        out.add("  the desk is close, with room for only three: which three should be on it?");
        out.add("  a book that was just read is likely to be read again, so the one unread for longest goes back");

        out.heading("Three books on the desk");
        GenericLruCache<String, Book> desk = new GenericLruCache<>(3);
        read(desk, "Emma", out);
        read(desk, "Dracula", out);
        read(desk, "Ulysses", out);

        out.heading("Reading one again");
        read(desk, "Emma", out);
        out.add("  Emma was the oldest, and is now the newest: it is unlinked from the end and linked at the front");

        out.heading("A fourth book");
        read(desk, "Persuasion", out);
        out.add("  Emma stays because it was read again; Dracula had been left alone for longest");
        read(desk, "Dracula", out);

        out.heading("Two structures, one set of books");
        out.add("  a hash table alone finds a book in one step, but cannot say which is the oldest");
        out.add("  a linked list alone knows the oldest, but has to be searched from one end");
        out.add("  here every book is in both, so finding, moving and dropping it take a step each");

        out.heading("Any key, any value");
        GenericLruCache<Integer, Book> byNumber = new GenericLruCache<>(2);
        byNumber.put(101, new Book("Emma", 474));
        byNumber.put(102, new Book("Dracula", 418));
        byNumber.get(101);
        out.add("  GenericLruCache<Integer, Book> with room for two: adding number 103 drops " + byNumber.put(103, new Book("Ulysses", 730)));
        out.add("  number 101 is " + byNumber.get(101));

        out.heading("Good days and bad days");
        out.add("  1,000 reads, mostly of two favourites, on a desk for 3: " + hits(3, true) + " found on the desk");
        out.add("  1,000 reads, going round 4 books in order, on a desk for 3: " + hits(3, false) + " found on the desk");
        out.add("  each book is dropped just before it is wanted again; on a desk for 4: " + hits(4, false));
        int n = 1000;
        GenericLruCache<String, Book> big = new GenericLruCache<>(n);
        for (int i = 0; i < 3 * n; i++) {
            big.put("book " + i, book("one"));
        }
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.get("book " + (2 * n + i));
            costs[i] = big.steps().compares();
        }
        out.add("  finding one of 1,000: " + Costs.bestAverageWorst(costs) + " comparisons");
        out.add("  get and put: O(1) on average, O(n) if every key has the same hash");
        out.add("  space: O(capacity), three pointers for each entry, however many books the library has");
        out.add("  already in Java: java.util.LinkedHashMap, with accessOrder set and removeEldestEntry overridden");
        return out.text();
    }
}
