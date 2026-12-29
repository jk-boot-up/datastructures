package com.jk.explore.indexedpriorityqueuegeneric;

/**
 * An indexed priority queue: a binary heap in which every item can be found, so its priority can be changed.
 *
 * <p>The items are numbered from 0. The heap keeps the numbers of the items, with the smallest priority at the
 * front. A second array says, for each item, at which place of the heap it is now. Whenever an item moves, both
 * are changed. So an item is found in one step, and after a change it only has to climb or sink.
 *
 * @param <E> the type of the priorities, which must have an order
 */
public final class GenericIndexedPriorityQueue<E extends Comparable<E>> {

    private static final int NOT_IN = -1;

    private final int[] heap;                   // the item at each place, row after row
    private final int[] places;                 // the place of each item, or NOT_IN
    private final E[] priorities;               // the priority of each item
    private int size;
    private final StepCounter steps = new StepCounter();

    /** An empty queue for the items 0 to items - 1. O(items). */
    @SuppressWarnings("unchecked")
    public GenericIndexedPriorityQueue(int items) {
        heap = new int[items];
        places = new int[items];
        priorities = (E[]) new Comparable<?>[items];
        for (int item = 0; item < items; item++) {
            places[item] = NOT_IN;
        }
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    public boolean contains(int item) {
        return places[item] != NOT_IN;
    }

    /** The place of an item in the heap, or -1 when it is not in. O(1). */
    public int placeOf(int item) {
        return places[item];
    }

    /** The item at a place of the heap, where place 0 is the front. */
    public int itemAt(int place) {
        if (place < 0 || place >= size) {
            throw new IndexOutOfBoundsException("place " + place + " of " + size);
        }
        return heap[place];
    }

    /** @throws IllegalArgumentException when the item is not in */
    public E priorityOf(int item) {
        if (!contains(item)) {
            throw new IllegalArgumentException("item " + item + " is not in the queue");
        }
        return priorities[item];
    }

    /** Insertion: at the end, and then up. Average O(1), worst O(log n). @return false if the item was in already */
    public boolean insert(int item, E priority) {
        if (contains(item)) {
            return false;
        }
        priorities[item] = priority;
        set(size, item);
        size++;
        climb(item);
        return true;
    }

    /** Gives an item a new priority, smaller or larger. O(log n). @return false if the item is not in */
    public boolean change(int item, E priority) {
        if (!contains(item)) {
            return false;
        }
        priorities[item] = priority;
        climb(item);                            // only one of the two does anything
        sink(item);
        return true;
    }

    /**
     * The item with the smallest priority, which stays in the queue. O(1).
     *
     * @throws IllegalStateException "underflow" when the queue is empty
     */
    public int first() {
        if (size == 0) {
            throw new IllegalStateException("underflow: the queue is empty");
        }
        return heap[0];
    }

    /**
     * Takes the item with the smallest priority out. O(log n).
     *
     * @throws IllegalStateException "underflow" when the queue is empty
     */
    public int removeFirst() {
        int item = first();
        remove(item);
        return item;
    }

    /** Takes any item out: the last one goes to its place, and then up or down. O(log n). @return false if it was not in */
    public boolean remove(int item) {
        if (!contains(item)) {
            return false;
        }
        size--;
        int last = heap[size];
        set(places[item], last);
        places[item] = NOT_IN;
        priorities[item] = null;                // so the queue does not keep it alive
        if (last != item) {
            climb(last);
            sink(last);
        }
        return true;
    }

    /** Puts an item at a place, and writes the place down. The two arrays are only ever changed together. */
    private void set(int place, int item) {
        heap[place] = item;
        places[item] = place;
    }

    private boolean before(int item, int other) {
        return priorities[item].compareTo(priorities[other]) < 0;
    }

    private void climb(int item) {
        int place = places[item];
        while (place > 0 && before(item, heap[(place - 1) / 2])) {
            set(place, heap[(place - 1) / 2]);
            steps.move();
            place = (place - 1) / 2;
        }
        set(place, item);
    }

    private void sink(int item) {
        int place = places[item];
        while (2 * place + 1 < size) {
            int below = 2 * place + 1;
            if (below + 1 < size && before(heap[below + 1], heap[below])) {
                below++;                        // the one of the two below that comes first
            }
            if (!before(heap[below], item)) {
                break;
            }
            set(place, heap[below]);
            steps.move();
            place = below;
        }
        set(place, item);
    }
}
