package com.jk.explore.persistentlistgeneric;

/**
 * A list that never changes. Each change gives a new list, and the old one stays as it was.
 *
 * <p>The two share all nodes behind the change. Only the nodes in front of it have to be made again, because the first
 * of them has to lead to something new, and so has the one before it, up to the front.
 *
 * @param <V> the type of the values
 */
public final class GenericPersistentList<V> {

    private final Node<V> head;
    private final int size;
    private final StepCounter steps;        // shared by all lists that were made from the same one

    /** An empty list. */
    public GenericPersistentList() {
        this(null, 0, new StepCounter());
    }

    private GenericPersistentList(Node<V> head, int size, StepCounter steps) {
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
        return nodeAt(place).value();
    }

    /** A list with one more value at the front. Always O(1): one new node, and all others are shared. */
    public GenericPersistentList<V> withFirst(V value) {
        steps.copy();
        return new GenericPersistentList<>(new Node<V>(value, head), size + 1, steps);
    }

    /** The list behind the first value. Always O(1), and nothing is made. */
    public GenericPersistentList<V> withoutFirst() {
        if (size == 0) {
            throw new IllegalStateException("underflow: the list is empty");
        }
        return new GenericPersistentList<>(head.next(), size - 1, steps);
    }

    /** A list with another value at a place. Best O(1), average and worst O(n). */
    public GenericPersistentList<V> with(int place, V value) {
        check(place, size - 1);
        steps.copy();
        return copied(place, new Node<V>(value, nodeAt(place).next()), size);
    }

    /** A list with one more value at a place, and all from there on come behind it. Best O(1), average and worst O(n). */
    public GenericPersistentList<V> withInserted(int place, V value) {
        check(place, size);
        steps.copy();
        return copied(place, new Node<V>(value, nodeAt(place)), size + 1);
    }

    /** A list without the value at a place. Best O(1), average and worst O(n). */
    public GenericPersistentList<V> without(int place) {
        check(place, size - 1);
        return copied(place, nodeAt(place).next(), size - 1);
    }

    /** The node at a place, or null behind the last one. */
    private Node<V> nodeAt(int place) {
        Node<V> node = head;
        for (int i = 0; i < place; i++) {
            node = node.next();
        }
        return node;
    }

    /** A list of copies of the first nodes, with the rest behind them. */
    private GenericPersistentList<V> copied(int count, Node<V> rest, int newSize) {
        Node<V> first = rest;
        Node<V> last = null;
        Node<V> old = head;
        for (int i = 0; i < count; i++) {
            steps.copy();
            Node<V> copy = new Node<V>(old.value(), rest);
            if (last == null) {
                first = copy;
            } else {
                last.next = copy;
            }
            last = copy;
            old = old.next();
        }
        return new GenericPersistentList<>(first, newSize, steps);
    }

    private void check(int place, int last) {
        if (place < 0 || place > last) {
            throw new IndexOutOfBoundsException("place " + place + " of " + size);
        }
    }
}
