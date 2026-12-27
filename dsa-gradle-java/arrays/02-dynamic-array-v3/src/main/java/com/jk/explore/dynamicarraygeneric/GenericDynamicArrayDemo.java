package com.jk.explore.dynamicarraygeneric;

/** Follows a music playlist from its first song to a long one: it grows, is searched, reordered and shortened. */
public final class GenericDynamicArrayDemo {

    private GenericDynamicArrayDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    static Song song(String title, int seconds) {
        return new Song(title, seconds);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A playlist with a fixed length");
        out.add("  a plain array of 4 songs is full after 4, and the fifth has nowhere to go");
        out.add("  room for 10,000 songs would nearly always be empty");

        out.heading("Songs are added");
        GenericDynamicArray<Song> playlist = new GenericDynamicArray<>();
        out.add("  a new playlist: size " + playlist.size() + ", capacity " + playlist.capacity());
        playlist.append(song("Sunrise", 180));
        playlist.append(song("Rainfall", 215));
        playlist.append(song("Midnight", 242));
        playlist.append(song("Harbour", 199));
        out.add("  four songs: " + playlist.traverse());
        out.add("  size " + playlist.size() + ", capacity " + playlist.capacity() + ": full");

        out.heading("The fifth song");
        playlist.steps().reset();
        playlist.append(song("Lanterns", 201));
        out.add("  append(Lanterns): a new array of " + playlist.capacity() + ", " + playlist.steps().copies()
                + " songs copied, 1 written" + "");
        playlist.steps().reset();
        playlist.append(song("Fireflies", 188));
        out.add("  append(Fireflies): " + playlist.steps().copies() + " copied, " + playlist.steps().writes()
                + " written, because there is room again");

        out.heading("Finding and moving songs");
        playlist.steps().reset();
        int at = playlist.linearSearch(song("Harbour", 199));
        out.add("  linearSearch(Harbour) = " + at + ": " + playlist.steps().compares() + " comparisons" + "");
        playlist.steps().reset();
        Song moved = playlist.deleteAt(at);
        out.add("  deleteAt(" + at + ") = " + moved + ": " + playlist.steps().shifts() + " shifts left");
        playlist.steps().reset();
        playlist.insertAt(0, moved);
        out.add("  insertAt(0): " + playlist.steps().shifts() + " shifts right");
        out.add("  " + playlist);

        out.heading("Songs are taken off");
        int before = playlist.capacity();
        while (playlist.capacity() == before) {
            playlist.deleteAtEnd();
        }
        out.add("  down to " + playlist.size() + " songs in " + before + " places: only a quarter full, so the array halves to "
                + playlist.capacity());
        while (!playlist.isEmpty()) {
            playlist.deleteAtEnd();
        }
        try {
            playlist.deleteAtEnd();
            throw new AssertionError("an empty playlist gave a song");
        } catch (IllegalStateException e) {
            out.add("  deleteAtEnd() on an empty playlist: " + e.getMessage());
        }

        out.heading("One dynamic array, any type");
        GenericDynamicArray<Integer> lengths = new GenericDynamicArray<>();
        lengths.append(180);
        lengths.append(215);
        out.add("  GenericDynamicArray<Integer> for lengths in seconds: " + lengths);
        out.add("  appending a String to it does not compile; inside is an Object[], because Java cannot create new T[n]");
        out.add("  search finds an equal Song, not only the same object, because it calls equals");

        out.heading("Good days and bad days");
        int n = 1025;
        long[] append = new long[n];
        GenericDynamicArray<Integer> big = new GenericDynamicArray<>();
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.append(i);
            append[i] = big.steps().copies() + big.steps().writes();
        }
        out.add("  append, 1,025 times: " + Costs.bestAverageWorst(append) + " copies and writes");
        out.add("  the worst one doubled the array; doubling is so rare that the average stays small: O(1) amortised");
        long[] search = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.linearSearch(i);
            search[i] = big.steps().compares();
        }
        out.add("  search: " + Costs.bestAverageWorst(search) + " comparisons");
        out.add("  insert or delete at the beginning: every song shifts, O(n); at the end: none");
        out.add("  space: O(n), with 1,025 songs in " + Costs.number(big.capacity()) + " places just after doubling: the most waste there is while growing");
        out.add("  already in Java: java.util.ArrayList");
        return out.text();
    }
}
