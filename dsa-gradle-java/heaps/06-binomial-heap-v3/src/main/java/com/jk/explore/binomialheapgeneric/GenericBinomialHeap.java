package com.jk.explore.binomialheapgeneric;

/**
 * A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.
 *
 * <p>In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size
 * by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.
 *
 * <p>To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and
 * carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick.
 * The adding is written as a loop over the sizes.
 *
 * @param <E> the type of the elements, which must have an order
 */
public final class GenericBinomialHeap<E extends Comparable<E>> {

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

    /** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
    public void insert(E value) {
        root = join(root, new Node<>(value));
        size++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(log n). */
    public void merge(GenericBinomialHeap<E> other) {
        if (other != this) {
            root = join(root, other.root);
            size += other.size;
            other.root = null;
            other.size = 0;
        }
    }

    /** The top of the tree with the smallest element. There are at most log2(n) + 1 trees to look at. */
    private Node<E> smallestTop() {
        if (root == null) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        Node<E> smallest = root;
        for (Node<E> top = root.next; top != null; top = top.next) {
            if (smaller(top.value, smallest.value)) {
                smallest = top;
            }
        }
        return smallest;
    }

    /**
     * The smallest element, which stays in the heap. O(log n).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E first() {
        return smallestTop().value;
    }

    /**
     * Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public E removeFirst() {
        Node<E> gone = smallestTop();
        if (gone == root) {
            root = gone.next;
        } else {
            Node<E> before = root;
            while (before.next != gone) {
                before = before.next;
            }
            before.next = gone.next;
        }
        Node<E> trees = null;                        // the ones below it, turned round: the smallest tree first
        for (Node<E> tree = gone.below; tree != null; ) {
            Node<E> next = tree.next;
            tree.next = trees;
            trees = tree;
            tree = next;
        }
        root = join(root, trees);
        size--;
        return gone.value;
    }

    /** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
    private Node<E> link(Node<E> a, Node<E> b) {
        Node<E> top = smaller(b.value, a.value) ? b : a;
        Node<E> under = top == a ? b : a;
        under.next = top.below;
        top.below = under;
        top.size *= 2;
        return top;
    }

    /** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
    private Node<E> join(Node<E> a, Node<E> b) {
        Node<E> first = null;
        Node<E> last = null;
        Node<E> carry = null;
        while (carry != null || (a != null && b != null)) {
            int size = carry != null ? carry.size : a.size < b.size ? a.size : b.size;
            Node<E> one = carry;
            carry = null;
            if (a != null && a.size == size) {
                Node<E> rest = a.next;
                if (one == null) {
                    one = a;
                } else {
                    carry = link(one, a);
                    one = null;
                }
                a = rest;
            }
            if (b != null && b.size == size) {
                Node<E> rest = b.next;
                if (one == null) {
                    one = b;
                } else {
                    carry = link(one, b);
                    one = null;
                }
                b = rest;
            }
            if (one != null) {         // the only one of its size, so it stays
                if (last == null) {
                    first = one;
                } else {
                    last.next = one;
                }
                last = one;
            }
        }
        Node<E> others = a == null ? b : a;
        if (last == null) {
            return others;
        }
        last.next = others;
        return first;
    }

    private boolean smaller(E a, E b) {
        steps.compare();
        return a.compareTo(b) < 0;
    }
}
