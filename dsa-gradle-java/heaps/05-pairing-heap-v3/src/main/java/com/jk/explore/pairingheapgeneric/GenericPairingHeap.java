package com.jk.explore.pairingheapgeneric;

/**
 * A pairing heap: a heap of nodes with pointers that puts work off until it has to be done.
 *
 * <p>A node may have any number of nodes below it, and none of them is smaller. To merge two heaps, their two top
 * nodes are compared, and the larger one is hung below the smaller one. That is all, and an insertion is the same.
 *
 * <p>The tidying up is left to the removal. When the top is taken, a row of nodes is left. First they are joined
 * in pairs, and then the pairs are joined to one heap, from the last to the first.
 * That is written with two loops.
 *
 * @param <E> the type of the elements, which must have an order
 */
public final class GenericPairingHeap<E extends Comparable<E>> {

    private Node<E> root;
    private int size;
    private final StepCounter steps = new StepCounter();

    public Node<E> root() {
        return root;
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Insertion: a heap with only the new element is merged with this one. O(1). */
    public void insert(E value) {
        root = join(root, new Node<>(value));
        size++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(1). */
    public void merge(GenericPairingHeap<E> other) {
        if (other != this) {
            root = join(root, other.root);
            size += other.size;
            other.root = null;
            other.size = 0;
        }
    }

    /**
     * The smallest element, which stays in the heap. O(1).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E first() {
        if (root == null) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        return root.value;
    }

    /**
     * Takes the smallest element out, and joins the row of nodes that is left. Average O(log n) over many
     * operations, worst O(n) for a single one.
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E removeFirst() {
        E first = first();
        root = joinAll(root.below);
        size--;
        return first;
    }

    /** Hangs the larger one of two top nodes below the smaller one. Either may be null. */
    private Node<E> join(Node<E> a, Node<E> b) {
        if (a == null || b == null) {
            return a == null ? b : a;
        }
        Node<E> top = smaller(b.value, a.value) ? b : a;
        Node<E> under = top == a ? b : a;
        under.next = top.below;
        top.below = under;
        return top;
    }

    private Node<E> joinAll(Node<E> first) {
        Node<E> pairs = null;                        // the pairs so far, the last one first
        while (first != null) {
            Node<E> second = first.next;
            Node<E> rest = second == null ? null : second.next;
            first.next = null;
            if (second != null) {
                second.next = null;
            }
            Node<E> pair = join(first, second);
            pair.next = pairs;
            pairs = pair;
            first = rest;
        }
        Node<E> top = null;
        while (pairs != null) {
            Node<E> rest = pairs.next;
            pairs.next = null;
            top = join(pairs, top);
            pairs = rest;
        }
        return top;
    }

    private boolean smaller(E a, E b) {
        steps.compare();
        return a.compareTo(b) < 0;
    }
}
