package com.jk.explore.circularbuffergeneric;

/**
 * A circular buffer of any type of object: a fixed array whose end joins back to its beginning, so when
 * it is full each new element replaces the oldest one.
 *
 * <p>{@code head} is the index of the oldest element and {@code size} says how many are in use. The
 * element at position {@code i} from the oldest is in {@code arr[(head + i) % capacity]}: the
 * remainder turns the place after the last one into place 0. Nothing is ever shifted and the array
 * never grows, so writing and reading are O(1) in every case and the memory never changes.
 *
 * @param <T> the type of the elements
 */
public class GenericCircularBuffer<T> {

    private final Object[] arr;
    private int head;           // index of the oldest element
    private int size;
    private final StepCounter steps = new StepCounter();

    /** @throws IllegalArgumentException if {@code capacity} is less than 1 */
    public GenericCircularBuffer(int capacity) {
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

    public boolean isFull() {
        return size == arr.length;
    }

    /** The index of the oldest element. */
    public int head() {
        return head;
    }

    /** The index the next element will be written to. */
    public int tail() {
        return (head + size) % arr.length;
    }

    public StepCounter steps() {
        return steps;
    }

    /**
     * Write: stores the element after the newest one. In a full buffer that place holds the oldest
     * element, which is replaced. O(1) in every case.
     *
     * @return the element that was replaced, or null if there was room
     */
    @SuppressWarnings("unchecked")
    public T write(T value) {
        int at = tail();
        T replaced = (T) arr[at];
        arr[at] = value;
        steps.step();
        if (isFull()) {
            head = (head + 1) % arr.length;     // the second oldest is now the oldest
        } else {
            size++;
        }
        return replaced;
    }

    /**
     * Read: takes the oldest element out. O(1) in every case.
     *
     * @throws IllegalStateException "underflow" when the buffer is empty
     */
    @SuppressWarnings("unchecked")
    public T read() {
        if (isEmpty()) {
            throw new IllegalStateException("underflow: the buffer is empty");
        }
        T value = (T) arr[head];
        arr[head] = null;
        head = (head + 1) % arr.length;
        size--;
        steps.step();
        return value;
    }

    /** The element {@code i} places after the oldest, left where it is. O(1): the index is computed. */
    @SuppressWarnings("unchecked")
    public T get(int i) {
        if (i < 0 || i >= size) {
            throw new IndexOutOfBoundsException("Index " + i + " out of bounds for length " + size);
        }
        steps.step();
        return (T) arr[(head + i) % arr.length];
    }

    /** Display: the elements from the oldest to the newest. O(n). */
    public String display() {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < size; i++) {
            s.append(i > 0 ? ", " : "").append(get(i));
        }
        return s.append(']').toString();
    }

    /** The array as it lies in memory, "-" for an empty place: not in time order once it has wrapped. */
    public String places() {
        StringBuilder s = new StringBuilder("|");
        for (int i = 0; i < arr.length; i++) {
            s.append(' ').append(arr[i] == null ? "-" : arr[i]).append(" |");
        }
        return s.toString();
    }
}
