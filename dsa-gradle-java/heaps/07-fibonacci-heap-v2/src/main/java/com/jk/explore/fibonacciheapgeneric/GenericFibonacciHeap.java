package com.jk.explore.fibonacciheapgeneric;

/**
 * A Fibonacci heap: a ring of trees, made for elements that often become smaller.
 *
 * <p>In each tree nothing is smaller than what is above it, and the heap remembers the smallest of the tops. A new
 * element is a tree of its own. When an element becomes smaller than the one above it, it is taken off, with
 * everything below it, and is a tree of its own as well. A node that loses a second one is taken off too, so the
 * trees do not become thin.
 *
 * <p>The tidying up is left to the removal: trees whose tops have the same number of nodes right below them are
 * joined, until all these numbers are different.
 *
 * @param <E> the type of the elements, which must have an order
 */
public final class GenericFibonacciHeap<E extends Comparable<E>> {

    private static final int MOST_CHILDREN = 64;        // more than any heap that fits in memory can need

    private Node<E> first;                       // the smallest of the tops
    private int size;
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /**
     * The node with the smallest element, which stays in the heap. O(1).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public Node<E> first() {
        if (first == null) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        return first;
    }

    /** Insertion: one more tree in the ring. O(1). @return the node, which is needed to make its value smaller */
    public Node<E> insert(E value) {
        Node<E> node = new Node<>(value);
        addTree(node);
        size++;
        return node;
    }

    /** Takes every tree of another heap, which is empty afterwards: two rings become one. O(1). */
    public void merge(GenericFibonacciHeap<E> other) {
        if (other == this || other.first == null) {
            return;
        }
        if (first == null) {
            first = other.first;
        } else {
            Node<E> end = first.left;
            Node<E> otherEnd = other.first.left;
            end.right = other.first;
            other.first.left = end;
            otherEnd.right = first;
            first.left = otherEnd;
            if (smaller(other.first.value, first.value)) {
                first = other.first;
            }
        }
        size += other.size;
        other.first = null;
        other.size = 0;
    }

    /**
     * Makes an element of this heap smaller. O(1) on average over many operations.
     *
     * @throws IllegalArgumentException when the new value is larger than the old one
     */
    public void decrease(Node<E> node, E value) {
        if (smaller(node.value, value)) {
            throw new IllegalArgumentException(value + " is larger than " + node.value);
        }
        node.value = value;
        Node<E> above = node.above;
        if (above != null && smaller(value, above.value)) {
            takeOff(node);
            while (above.above != null && above.lostOne) {      // it loses its second one, so it goes too
                Node<E> next = above.above;
                takeOff(above);
                above = next;
            }
            above.lostOne = above.above != null;
        }
        if (smaller(value, first.value)) {
            first = node;
        }
    }

    /**
     * Takes the smallest element out, and tidies up. Average O(log n) over many operations, worst O(n) for one.
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E removeFirst() {
        Node<E> gone = first();
        while (gone.below != null) {            // the ones below it become trees of their own
            Node<E> child = gone.below;
            leaveRing(child);
            child.above = null;
            child.lostOne = false;
            joinRing(gone, child);
        }
        Node<E> rest = gone.right == gone ? null : gone.right;
        leaveRing(gone);
        first = null;
        tidyUp(rest);
        size--;
        return gone.value;
    }

    /** Joins trees whose tops have the same number of children, until there are no two alike. */
    @SuppressWarnings("unchecked")
    private void tidyUp(Node<E> ring) {
        Node<E>[] trees = (Node<E>[]) new Node<?>[MOST_CHILDREN];       // the tree whose top has 0, 1, 2, ... children
        while (ring != null) {
            Node<E> top = ring;
            ring = top.right == top ? null : top.right;
            leaveRing(top);
            while (trees[top.children] != null) {
                Node<E> other = trees[top.children];
                trees[top.children] = null;
                top = link(other, top);
            }
            trees[top.children] = top;
        }
        for (Node<E> tree : trees) {
            if (tree != null) {
                addTree(tree);
            }
        }
    }

    /** Hangs the larger one of two tops below the smaller one. */
    private Node<E> link(Node<E> a, Node<E> b) {
        steps.link();
        Node<E> top = smaller(b.value, a.value) ? b : a;
        Node<E> under = top == a ? b : a;
        under.above = top;
        if (top.below == null) {
            top.below = under;
        } else {
            joinRing(top.below, under);
        }
        top.children++;
        return top;
    }

    /** Takes a node away from the one above it, and makes it a tree of the heap. */
    private void takeOff(Node<E> node) {
        steps.cut();
        leaveRing(node);
        node.above = null;
        node.lostOne = false;
        addTree(node);
    }

    private void addTree(Node<E> tree) {
        if (first == null) {
            first = tree;
            return;
        }
        joinRing(first, tree);
        if (smaller(tree.value, first.value)) {
            first = tree;
        }
    }

    /** Puts a single node to the left of another one, which is the end of the ring that begins there. */
    private static <T extends Comparable<T>> void joinRing(Node<T> place, Node<T> node) {
        node.left = place.left;
        node.right = place;
        place.left.right = node;
        place.left = node;
    }

    /** Takes a node out of its ring. The node above it must not point at it any more. */
    private static <T extends Comparable<T>> void leaveRing(Node<T> node) {
        if (node.above != null) {
            node.above.children--;
            if (node.above.below == node) {
                node.above.below = node.right == node ? null : node.right;
            }
        }
        node.left.right = node.right;
        node.right.left = node.left;
        node.left = node;
        node.right = node;
    }

    private boolean smaller(E a, E b) {
        return a.compareTo(b) < 0;
    }
}
