package com.jk.explore.binomialheap;

/**
 * A binomial heap: a row of trees with 1, 2, 4, 8, ... nodes, and never two of the same size.
 *
 * <p>In each tree nothing is smaller than what is above it. Two trees of the same size become one of twice the size
 * by a single comparison. So the row looks like the number of elements written with ones and twos: 7 is 4 + 2 + 1.
 *
 * <p>To merge two heaps is to add two such numbers. Where both have a tree of the same size, the two are joined and
 * carried to the next size. With n elements there are at most log2(n) + 1 trees, so that is quick.
 * The adding is written as a loop over the sizes.
 */
public final class BinomialHeap {

    private Node root;
    private int size;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Insertion: a heap with only the new element is merged with this one. Best and average O(1), worst O(log n). */
    public void insert(int value) {
        root = join(root, new Node(value));
        size++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(log n). */
    public void merge(BinomialHeap other) {
        if (other != this) {
            root = join(root, other.root);
            size += other.size;
            other.root = null;
            other.size = 0;
        }
    }

    /** The top of the tree with the smallest element. There are at most log2(n) + 1 trees to look at. */
    private Node smallestTop() {
        if (root == null) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        Node smallest = root;
        for (Node top = root.next; top != null; top = top.next) {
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
    public int first() {
        return smallestTop().value;
    }

    /**
     * Takes the smallest element out. The trees below it are a heap too, and are merged with the others. O(log n).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public int removeFirst() {
        Node gone = smallestTop();
        if (gone == root) {
            root = gone.next;
        } else {
            Node before = root;
            while (before.next != gone) {
                before = before.next;
            }
            before.next = gone.next;
        }
        Node trees = null;                        // the ones below it, turned round: the smallest tree first
        for (Node tree = gone.below; tree != null; ) {
            Node next = tree.next;
            tree.next = trees;
            trees = tree;
            tree = next;
        }
        root = join(root, trees);
        size--;
        return gone.value;
    }

    /** Makes one tree of two that have the same size: the larger top goes below the smaller one. */
    private Node link(Node a, Node b) {
        Node top = smaller(b.value, a.value) ? b : a;
        Node under = top == a ? b : a;
        under.next = top.below;
        top.below = under;
        top.size *= 2;
        return top;
    }

    /** Adds two rows of trees, as two numbers are added, with a tree that is carried to the next size. */
    private Node join(Node a, Node b) {
        Node first = null;
        Node last = null;
        Node carry = null;
        while (carry != null || (a != null && b != null)) {
            int size = carry != null ? carry.size : a.size < b.size ? a.size : b.size;
            Node one = carry;
            carry = null;
            if (a != null && a.size == size) {
                Node rest = a.next;
                if (one == null) {
                    one = a;
                } else {
                    carry = link(one, a);
                    one = null;
                }
                a = rest;
            }
            if (b != null && b.size == size) {
                Node rest = b.next;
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
        Node others = a == null ? b : a;
        if (last == null) {
            return others;
        }
        last.next = others;
        return first;
    }

    private boolean smaller(int a, int b) {
        steps.compare();
        return a < b;
    }
}
