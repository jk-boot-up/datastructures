package com.jk.explore.queuegeneric;

/**
 * The line kept in a plain array, front at index 0: what a queue is an improvement on. Every time
 * the front leaves, everyone behind has to shift one place.
 */
final class ArrayLine {

    private final String[] arr;
    private int n;
    private long shifts;

    ArrayLine(int capacity) {
        arr = new String[capacity];
    }

    void join(String value) {
        arr[n] = value;
        n++;
    }

    /** Takes the front and shifts everyone else one place forward. O(n). */
    String leave() {
        String first = arr[0];
        for (int i = 0; i < n - 1; i++) {
            arr[i] = arr[i + 1];
            shifts++;
        }
        n--;
        arr[n] = null;
        return first;
    }

    long shifts() {
        return shifts;
    }
}
