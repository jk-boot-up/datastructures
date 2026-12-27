package com.jk.explore.stackgeneric;

/**
 * A stack of any type of object on a fixed array: elements are added and removed at one end only, the top.
 *
 * <p>Written the way a C textbook writes it: the elements sit in {@code arr[0]} to
 * {@code arr[top]}, and {@code top} is the index of the last one pushed, so an empty stack has
 * {@code top == -1}. Push and pop move {@code top} by one and touch one place, however many
 * elements there are. The last element in is the first out (LIFO).
 *
 * <p>The type parameter changes what is stored, not how: Java cannot create {@code new T[n]}
 * because {@code T} is erased when the program is compiled, so the array is an {@code Object[]} and an
 * element is cast back to {@code T} as it leaves.
 *
 * @param <T> the type of the elements
 */
public class GenericStack<T> {

    private final Object[] arr;
    private int top = -1;
    private final StepCounter steps = new StepCounter();

    /**
     * An empty stack with room for {@code capacity} elements.
     *
     * @throws IllegalArgumentException if {@code capacity} is less than 1
     */
    public GenericStack(int capacity) {
        if (capacity < 1) {
            throw new IllegalArgumentException("capacity must be at least 1: " + capacity);
        }
        this.arr = new Object[capacity];
    }

    /** The number of elements. O(1). */
    public int size() {
        return top + 1;
    }

    public int capacity() {
        return arr.length;
    }

    /** The index of the top element, or -1 when the stack is empty. */
    public int top() {
        return top;
    }

    public boolean isEmpty() {
        return top == -1;
    }

    public boolean isFull() {
        return top == arr.length - 1;
    }

    public StepCounter steps() {
        return steps;
    }

    /**
     * Push: moves top up one place and stores the element there. O(1) in every case.
     *
     * @throws IllegalStateException "overflow" when the stack is full
     */
    public void push(T value) {
        if (isFull()) {
            throw new IllegalStateException("overflow: the stack is full (" + size() + " of " + arr.length + ")");
        }
        top++;
        arr[top] = value;
        steps.step();
    }

    /**
     * Pop: takes the top element and moves top down one place. O(1) in every case.
     *
     * @throws IllegalStateException "underflow" when the stack is empty
     */
    @SuppressWarnings("unchecked")
    public T pop() {
        if (isEmpty()) {
            throw new IllegalStateException("underflow: the stack is empty");
        }
        T value = (T) arr[top];
        arr[top] = null;            // so the garbage collector can free the element
        top--;
        steps.step();
        return value;
    }

    /** Peek: the top element, left where it is. O(1) in every case. */
    @SuppressWarnings("unchecked")
    public T peek() {
        if (isEmpty()) {
            throw new IllegalStateException("underflow: the stack is empty");
        }
        steps.step();
        return (T) arr[top];
    }

    /**
     * Search: how far below the top the nearest element equal to {@code key} is (0 for the top
     * itself), or -1. Best case O(1), at the top; average and worst case O(n).
     */
    public int search(T key) {
        for (int i = top; i >= 0; i--) {
            steps.step();
            if (arr[i].equals(key)) {
                return top - i;
            }
        }
        return -1;
    }

    /** Display: every element from the bottom to the top. O(n). */
    public String display() {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i <= top; i++) {
            steps.step();
            s.append(i > 0 ? ", " : "").append(arr[i]);
        }
        return s.append(isEmpty() ? "]" : " <- top]").toString();
    }

    /** The same text as {@link #display()}, without counting steps. */
    @Override
    public String toString() {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i <= top; i++) {
            s.append(i > 0 ? ", " : "").append(arr[i]);
        }
        return s.append(isEmpty() ? "]" : " <- top]").toString();
    }
}
