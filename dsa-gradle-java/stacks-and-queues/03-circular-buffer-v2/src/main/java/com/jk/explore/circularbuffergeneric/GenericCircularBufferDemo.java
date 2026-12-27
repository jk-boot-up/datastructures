package com.jk.explore.circularbuffergeneric;

/** Follows a dashcam that keeps only its last few clips, up to the moment they are needed. */
public final class GenericCircularBufferDemo {

    private GenericCircularBufferDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The clip recorded {@code second} seconds after eight o'clock. */
    static Clip clip(int second) {
        return new Clip("8:0" + second, 40 + second);
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A memory card that fills up");
        int perHour = 3600;
        out.add("  one clip a second is " + Costs.number(perHour) + " clips an hour, and nearly all are never watched");
        long shifts = 0;
        for (int i = 0; i < perHour; i++) {
            shifts += 60 - 1;               // drop the oldest of 60, shift the other 59
        }
        out.add("  keeping only the last 60 by shifting an array: " + Costs.number(shifts) + " shifts an hour");

        out.heading("Joining the end to the beginning");
        GenericCircularBuffer<Clip> camera = new GenericCircularBuffer<>(5);
        for (int s = 1; s <= 5; s++) {
            camera.write(clip(s));
        }
        out.add("  five clips in five places: " + camera.places());
        out.add("  head = " + camera.head() + " (the oldest), and the next write goes to (0 + 5) % 5 = " + camera.tail());

        out.heading("One more clip than there is room for");
        camera.steps().reset();
        out.add("  write(" + clip(6) + ") replaces " + camera.write(clip(6)) + ": " + camera.steps().steps() + " step, 0 shifts");
        out.add("  write(" + clip(7) + ") replaces " + camera.write(clip(7)));
        out.add("  in memory: " + camera.places());
        out.add("  in order:  " + camera.display() + ", starting at head = " + camera.head());

        out.heading("A bump in the road");
        out.add("  what happened just before? get(" + (camera.size() - 1) + ") = " + camera.get(camera.size() - 1));
        out.add("  and first? get(0) = " + camera.get(0) + ", at index (" + camera.head() + " + 0) % 5");

        out.heading("Saving the clips");
        StringBuilder saved = new StringBuilder();
        while (!camera.isEmpty()) {
            saved.append(' ').append(camera.read());
        }
        out.add("  read() takes the oldest first:" + saved);
        try {
            camera.read();
            throw new AssertionError("an empty buffer gave an element");
        } catch (IllegalStateException e) {
            out.add("  read() again: " + e.getMessage());
        }

        out.heading("One buffer, any type");
        GenericCircularBuffer<Integer> speeds = new GenericCircularBuffer<>(3);
        for (int v = 48; v <= 52; v++) {
            speeds.write(v);
        }
        out.add("  GenericCircularBuffer<Integer> keeps the last three speeds: " + speeds.display());
        out.add("  write returns null when nothing was replaced, so null itself is not a useful element");

        out.heading("Good days and bad days");
        int n = 1000;
        long[] write = new long[n];
        long[] read = new long[n];
        GenericCircularBuffer<Integer> big = new GenericCircularBuffer<>(100);
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.write(i);
            write[i] = big.steps().steps();
            big.steps().reset();
            big.get(big.size() / 2);
            read[i] = big.steps().steps();
        }
        out.add("  1,000 writes into 100 places");
        out.add("  write: " + Costs.bestAverageWorst(write) + " step");
        out.add("  get: " + Costs.bestAverageWorst(read) + " step");
        out.add("  space: the 100 places it began with, O(capacity), however much is written");
        out.add("  already in Java: no such class in java.util; ArrayDeque wraps round the same way inside, but grows");
        return out.text();
    }
}
