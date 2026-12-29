package com.jk.explore.persistentlistgenericrecursive;

/**
 * A list that never changes. Each change gives a new list, and the old one stays as it was.
 *
 * <p>The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first
 * of them has to lead to something new, and so has the one before it, up to the front.
 *
 * <p>The changes are written recursively: each call makes one node, and leaves the rest of the list to the next call.
 *
 * @param <V> the type of the values
 */
public final class GenericRecursivePersistentList<V> {

    private final Node<V> head;
    private final int size;
    private final StepCounter steps;        // shared by all lists that were made from the same one

    /** An empty list. */
    public GenericRecursivePersistentList() {
        this(null, 0, new StepCounter());
    }

    private GenericRecursivePersistentList(Node<V> head, int size, StepCounter steps) {
        this.head = head;
        this.size = size;
        this.steps = steps;
    }

    public int size() {
        return size;
    }

    public Node<V> head() {
        return head;
    }

    public StepCounter steps() {
        return steps;
    }

    /** O(1) at the front, O(n) at the end. */
    public V get(int place) {
        check(place, size - 1);
        return valueAt(head, place);
    }

    /** A list with one more value at the front. Always O(1): one new node, and all others are shared. */
    public GenericRecursivePersistentList<V> withFirst(V value) {
        steps.copy();
        return new GenericRecursivePersistentList<>(new Node<V>(value, head), size + 1, steps);
    }

    /** The list behind the first value. Always O(1), and nothing is made. */
    public GenericRecursivePersistentList<V> withoutFirst() {
        if (size == 0) {
            throw new IllegalStateException("underflow: the list is empty");
        }
        return new GenericRecursivePersistentList<>(head.next(), size - 1, steps);
    }

    /** A list with another value at a place. Best O(1), average and worst O(n). */
    public GenericRecursivePersistentList<V> with(int place, V value) {
        check(place, size - 1);
        return new GenericRecursivePersistentList<>(with(head, place, value), size, steps);
    }

    /** A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). */
    public GenericRecursivePersistentList<V> withInserted(int place, V value) {
        check(place, size);
        return new GenericRecursivePersistentList<>(withInserted(head, place, value), size + 1, steps);
    }

    /** A list without the value at a place. Best O(1), average and worst O(n). */
    public GenericRecursivePersistentList<V> without(int place) {
        check(place, size - 1);
        return new GenericRecursivePersistentList<>(without(head, place), size - 1, steps);
    }

    private V valueAt(Node<V> node, int place) {
        return place == 0 ? node.value() : valueAt(node.next(), place - 1);
    }

    private Node<V> with(Node<V> node, int place, V value) {
        steps.copy();
        return place == 0 ? new Node<V>(value, node.next()) : new Node<V>(node.value(), with(node.next(), place - 1, value));
    }

    private Node<V> withInserted(Node<V> node, int place, V value) {
        steps.copy();
        return place == 0 ? new Node<V>(value, node) : new Node<V>(node.value(), withInserted(node.next(), place - 1, value));
    }

    private Node<V> without(Node<V> node, int place) {
        if (place == 0) {
            return node.next();
        }
        steps.copy();
        return new Node<V>(node.value(), without(node.next(), place - 1));
    }

    private void check(int place, int last) {
        if (place < 0 || place > last) {
            throw new IndexOutOfBoundsException("place " + place + " of " + size);
        }
    }
}
