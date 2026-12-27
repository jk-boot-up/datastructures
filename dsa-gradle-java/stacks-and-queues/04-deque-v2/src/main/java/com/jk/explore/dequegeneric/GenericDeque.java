package com.jk.explore.dequegeneric;

/**
 * A deque (double-ended queue) of any type of object: elements join and leave at both ends.
 *
 * <p>The elements sit in a circular array: {@code front} is the index of the first one, and position
 * {@code i} is {@code arr[(front + i) % capacity]}. Inserting at the front steps front back one
 * place, wrapping from index 0 to the last index, so nothing is shifted at either end. A full array
 * is replaced by one twice as big: that insert is O(n), but it is rare, so an insert is O(1) amortised.
 *
 * @param <T> the type of the elements
 */
public class GenericDeque<T> {

    private Object[] arr;
    private int front;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** @throws IllegalArgumentException if {@code capacity} is less than 1 */
    public GenericDeque(int capacity) {
        if (capacity < 1) {
            throw new IllegalArgumentException("capacity must be at least 1: " + capacity);
        }
        arr = new Object[capacity];
    }

    public int size() {
        return size;
    }

    public int capacity() {
        return arr.length;
    }

    public boolean isEmpty() {
        return size == 0;
    }

    /** The index of the front element in the array. */
    public int frontIndex() {
        return front;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Insertion at the front: step front back one place and write there. O(1) amortised; O(n) when it has to grow. */
    public void insertFront(T value) {
        growIfFull();
        front = (front - 1 + arr.length) % arr.length;      // + length: Java's % keeps a minus sign
        arr[front] = value;
        steps.write();
        size++;
    }

    /** Insertion at the rear: write in the place after the last element. O(1) amortised; O(n) when it has to grow. */
    public void insertRear(T value) {
        growIfFull();
        arr[(front + size) % arr.length] = value;
        steps.write();
        size++;
    }

    /** Deletion at the front: front moves on one place. O(1) in every case. */
    @SuppressWarnings("unchecked")
    public T deleteFront() {
        checkNotEmpty();
        T value = (T) arr[front];
        arr[front] = null;
        front = (front + 1) % arr.length;
        size--;
        return value;
    }

    /** Deletion at the rear: there is one element fewer. O(1) in every case. */
    @SuppressWarnings("unchecked")
    public T deleteRear() {
        checkNotEmpty();
        int rear = (front + size - 1) % arr.length;
        T value = (T) arr[rear];
        arr[rear] = null;
        size--;
        return value;
    }

    /** The element at the front, left where it is. O(1). */
    public T front() {
        checkNotEmpty();
        return at(0);
    }

    /** The element at the rear, left where it is. O(1). */
    public T rear() {
        checkNotEmpty();
        return at(size - 1);
    }

    /** Display: every element from the front to the rear. O(n). */
    public String display() {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < size; i++) {
            s.append(i > 0 ? ", " : "").append(at(i));
        }
        return s.append(']').toString();
    }

    /** The array as it lies in memory, "-" for an empty place. */
    public String places() {
        StringBuilder s = new StringBuilder("|");
        for (int i = 0; i < arr.length; i++) {
            s.append(' ').append(arr[i] == null ? "-" : arr[i]).append(" |");
        }
        return s.toString();
    }

    @SuppressWarnings("unchecked")
    private T at(int i) {
        return (T) arr[(front + i) % arr.length];
    }

    /** Replaces a full array with one twice as big, copying the elements in order from index 0. O(n). */
    private void growIfFull() {
        if (size < arr.length) {
            return;
        }
        Object[] bigger = new Object[2 * arr.length];
        for (int i = 0; i < size; i++) {
            bigger[i] = arr[(front + i) % arr.length];
            steps.copy();
        }
        arr = bigger;
        front = 0;
    }

    private void checkNotEmpty() {
        if (isEmpty()) {
            throw new IllegalStateException("underflow: the deque is empty");
        }
    }
}
