package com.jk.explore.leftistheap;

/**
 * A leftist heap: a heap of nodes with pointers, made for merging.
 *
 * <p>No element is smaller than the one above it, so the smallest is at the top. There is one more rule. For
 * each node, count the steps to the nearest empty place below it. On the left this is never fewer than on the
 * right. So the way that always goes right is short: with n elements it has at most log2(n + 1) nodes.
 *
 * <p>Two heaps are merged along these two short ways, and nothing else is touched. Everything else is a merge:
 * a new element is a heap of one, and when the first is taken, the two parts below it are merged.
 * Merging is written with a loop that goes down and one that comes back up.
 */
public final class LeftistHeap {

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

    /** Insertion: a heap with only the new element is merged with this one. Best O(1), worst O(log n). */
    public void insert(int value) {
        root = join(root, new Node(value));
        size++;
    }

    /** Takes every element of another heap, which is empty afterwards. O(log n). */
    public void merge(LeftistHeap other) {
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
    public int first() {
        if (root == null) {
            throw new IllegalStateException("underflow: the heap is empty");
        }
        return root.value;
    }

    /**
     * Takes the smallest element out: the two parts below it are merged. O(log n).
     *
     * @throws IllegalStateException "underflow" when the heap is empty
     */
    public int removeFirst() {
        int first = first();
        root = join(root.left, root.right);
        size--;
        return first;
    }

    /** Puts the longer way on the left, and counts the way on the right again. */
    private static void settle(Node node) {
        if (node.left == null || node.right != null && node.left.way < node.right.way) {
            Node side = node.left;
            node.left = node.right;
            node.right = side;
        }
        node.way = node.right == null ? 1 : node.right.way + 1;
    }

    /** Merges two parts, either of which may be empty. @return the top node */
    private Node join(Node a, Node b) {
        Node one = a;
        Node two = b;
        Node back = null;                         // the way back: each node on it points up for now
        while (one != null && two != null) {
            if (smaller(two.value, one.value)) {
                Node other = one;
                one = two;
                two = other;
            }
            Node next = one.right;
            one.right = back;
            back = one;
            one = next;
        }
        Node top = one == null ? two : one;
        while (back != null) {
            Node above = back.right;
            back.right = top;
            settle(back);
            top = back;
            back = above;
        }
        return top;
    }

    private boolean smaller(int a, int b) {
        steps.compare();
        return a < b;
    }
}
