package com.jk.explore.daryheapgenericrecursive;

/**
 * A d-ary heap: a heap in which every element has up to d others below it, where a binary heap has two.
 *
 * <p>The rule is the same: no element is smaller than the one above it, so the smallest is at the front. The rows
 * are kept one after another in an array: with d ways down, the element above place i is at (i - 1) / d, and the
 * ones below it are at d x i + 1 up to d x i + d.
 *
 * <p>With more ways down there are fewer rows. So a new element climbs a shorter way. An element that sinks has a
 * shorter way too, but has to be compared with all the d below it in each row.
 * Climbing and sinking are written recursively, one call for each row.
 *
 * @param <E> the type of the elements, which must have an order
 */
public final class GenericRecursiveDAryHeap<E extends Comparable<E>> {

    private E[] arr;
    private int size;
    private final int ways;
    private final StepCounter steps = new StepCounter();

    /** An empty heap in which up to this many elements are below each one: 2 makes it a binary heap. */
    public GenericRecursiveDAryHeap(int ways) {
        if (ways < 2) {
            throw new IllegalArgumentException("a heap needs at least 2 ways down, not " + ways);
        }
        this.ways = ways;
        arr = newArray(8);
    }

    /** A heap of all these values at once: every place that has something below it sinks, from the last to the first. O(n). */
    public GenericRecursiveDAryHeap(int ways, E[] values) {
        this(ways);
        arr = newArray(Math.max(8, values.length));
        size = values.length;
        for (int i = 0; i < size; i++) {
            arr[i] = values[i];
        }
        for (int place = (size - 2 + ways) / ways - 1; place >= 0; place--) {
            sink(place, arr[place]);
        }
    }

    public int ways() {
        return ways;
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
     * Takes the smallest element out: the last one goes to the front, and then down. Best O(1), average and worst O(d x log n / log d).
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
        int newRow = 1;                         // with 4 ways down, the places 1, 5, 21 ... begin a row
        for (int i = 0; i < size; i++) {
            out.append(i == 0 ? "" : i == newRow ? " / " : " ").append(arr[i]);
            newRow = i == newRow ? ways * i + 1 : newRow;
        }
        return out.toString();
    }

    @SuppressWarnings("unchecked")
    private E[] newArray(int capacity) {
        return (E[]) new Comparable<?>[capacity];  // Java cannot create an array of a type parameter
    }

    private boolean smaller(E a, E b) {
        steps.compare();
        return a.compareTo(b) < 0;
    }

    /** The place of the smallest element just below a place, or -1 when nothing is below it. */
    private int smallestBelow(int place) {
        int first = ways * place + 1;
        int smallest = first;
        for (int next = first + 1; next <= first + ways - 1 && next < size; next++) {
            smallest = smaller(arr[next], arr[smallest]) ? next : smallest;
        }
        return first < size ? smallest : -1;
    }

    /** Finds the place for a value that starts at the given place, on the way up. */
    private void climb(int place, E value) {
        steps.enter();
        int above = (place - 1) / ways;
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
        int below = smallestBelow(place);
        if (below < 0 || !smaller(arr[below], value)) {
            arr[place] = value;                 // base case: nothing smaller is below it
        } else {
            arr[place] = arr[below];
            steps.move();
            sink(below, value);
        }
        steps.exit();
    }
}
