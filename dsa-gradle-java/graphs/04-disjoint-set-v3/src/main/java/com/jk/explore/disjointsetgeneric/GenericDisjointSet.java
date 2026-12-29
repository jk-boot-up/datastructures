package com.jk.explore.disjointsetgeneric;

/**
 * Elements in groups that never overlap, for two questions: are these two in the same group, and make one group of
 * these two.
 *
 * <p>Each element points at one above it, and the one at the top stands for the whole group. Two rules keep the way to
 * the top short. When two groups are joined, the top of the smaller one goes below the top of the larger one. And after
 * each search, all elements on the way point straight at the top.
 *
 * @param <V> the type of the elements
 */
public final class GenericDisjointSet<V> {

    private final V[] elements;
    private final int[] above;              // the number of the element above, or its own number at the top
    private final int[] members;            // at the top: how many elements the group has
    private int size;
    private int groups;
    private final StepCounter steps = new StepCounter();

    @SuppressWarnings("unchecked")
    public GenericDisjointSet(int capacity) {
        elements = (V[]) new Object[capacity];
        above = new int[capacity];
        members = new int[capacity];
    }

    public int size() {
        return size;
    }

    public int groups() {
        return groups;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds an element, which is a group of its own. O(1). @return its number */
    public int add(V element) {
        if (size == elements.length) {
            throw new IllegalStateException("overflow: there is only room for " + size + " elements");
        }
        elements[size] = element;
        above[size] = size;
        members[size] = 1;
        groups++;
        return size++;
    }

    public V element(int number) {
        check(number);
        return elements[number];
    }

    /** The number of the element above, or the element's own number when it is at the top. */
    public int above(int number) {
        check(number);
        return above[number];
    }

    /** The top of an element's group. Average almost O(1) over many searches, worst O(log n) for a single one. */
    public int find(int number) {
        check(number);
        int top = number;
        while (above[top] != top) {
            top = above[top];
            steps.up();
        }
        while (above[number] != top) {          // the same way again: all on it now point straight at the top
            int next = above[number];
            above[number] = top;
            number = next;
        }
        return top;
    }

    public boolean connected(int a, int b) {
        return find(a) == find(b);
    }

    /** How many elements the group of this one has. */
    public int members(int number) {
        return members[find(number)];
    }

    /** Makes one group of two. Costs two searches, and O(1) after that. @return false if they were in the same group */
    public boolean join(int a, int b) {
        int top = find(a);
        int other = find(b);
        if (top == other) {
            return false;
        }
        if (members[top] < members[other]) {
            int smaller = top;
            top = other;
            other = smaller;
        }
        above[other] = top;
        members[top] += members[other];
        groups--;
        return true;
    }

    private void check(int number) {
        if (number < 0 || number >= size) {
            throw new IndexOutOfBoundsException("element " + number + " of " + size);
        }
    }
}
