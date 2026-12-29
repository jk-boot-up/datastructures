package com.jk.explore.binaryheapgenericrecursive;

/**
 * A binary heap: the smallest element is always at the front, and nothing else is promised.
 *
 * <p>It is a binary tree in which no element is smaller than the one above it. Every row is full, except that
 * the last one may still be filling from the left. Such a tree has no gaps, so it needs no pointers and is kept
 * in an array, row after row: the element above place i is at (i - 1) / 2, and the two below it are at 2i + 1
 * and 2i + 2.
 *
 * <p>A new element starts at the end and climbs while it is smaller than the one above. When the first one is
 * taken, the last takes its place and sinks while one below it is smaller. Both ways are at most as long as the
 * tree is high.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * @param <E> the type of the elements, which must have an order
 */
public final class GenericRecursiveBinaryHeap<E extends Comparable<E>> {

    private E[] arr;
    private int size;
    private final StepCounter steps = new StepCounter();

    public GenericRecursiveBinaryHeap() {
        arr = newArray(8);
    }

    /** A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). */
    public GenericRecursiveBinaryHeap(E[] values) {
        arr = newArray(Math.max(8, values.length));
        size = values.length;
        for (int i = 0; i < size; i++) {
            arr[i] = values[i];
        }
        for (int place = size / 2 - 1; place >= 0; place--) {
            sink(place, arr[place]);
        }
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The element at a place of the array, where place 0 is the front. */
    public E at(int place) {
        if (place < 0 || place >= size) {
            throw new IndexOutOfBoundsException("place " + place + " of " + size);
        }
        return arr[place];
    }

    /** Insertion: at the end, and then up. Best and average O(1), worst O(log n), and O(n) when the array has to grow, which is rare. */
    public void insert(E value) {
        if (size == arr.length) {
            E[] bigger = newArray(2 * arr.length);
            for (int i = 0; i < size; i++) {
                bigger[i] = arr[i];
            }
            arr = bigger;
        }
        size++;
        climb(size - 1, value);
    }

    /**
     * The smallest element, which stays in the heap. O(1).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E first() {
        if (size == 0) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        return arr[0];
    }

    /**
     * Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(log n).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E removeFirst() {
        E first = first();
        size--;
        E last = arr[size];
        arr[size] = null;                       // so the heap does not keep it alive
        if (size > 0) {
            sink(0, last);
        }
        return first;
    }

    /** The elements row by row, with a stroke between two rows. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < size; i++) {
            boolean newRow = (i & (i + 1)) == 0;        // places 1, 3, 7, 15 ... begin a row
            out.append(i == 0 ? "" : newRow ? " / " : " ").append(arr[i]);
        }
        return out.toString();
    }

    @SuppressWarnings("unchecked")
    private E[] newArray(int capacity) {
        return (E[]) new Comparable<?>[capacity];  // Java cannot create an array of a type parameter
    }

    private static <T extends Comparable<T>> boolean smaller(T a, T b) {
        return a.compareTo(b) < 0;
    }

    /** Finds the place for a value that starts at the given place, on the way up. */
    private void climb(int place, E value) {
        steps.enter();
        int above = (place - 1) / 2;
        if (place == 0 || !smaller(value, arr[above])) {
            arr[place] = value;                 // base case: nothing larger is above it
        } else {
            arr[place] = arr[above];
            steps.move();
            climb(above, value);
        }
        steps.exit();
    }

    /** Finds the place for a value that starts at the given place, on the way down. */
    private void sink(int place, E value) {
        steps.enter();
        int below = 2 * place + 1;
        if (below + 1 < size && smaller(arr[below + 1], arr[below])) {
            below++;                            // the smaller of the two below
        }
        if (below >= size || !smaller(arr[below], value)) {
            arr[place] = value;                 // base case: nothing smaller is below it
        } else {
            arr[place] = arr[below];
            steps.move();
            sink(below, value);
        }
        steps.exit();
    }
}
