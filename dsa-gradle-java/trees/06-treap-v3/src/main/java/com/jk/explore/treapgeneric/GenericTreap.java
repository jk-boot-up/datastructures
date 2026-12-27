package com.jk.explore.treapgeneric;

/**
 * A treap: a search tree from left to right, and a heap from top to bottom. The name joins the two words.
 *
 * <p>Every key draws a random number when it arrives. Smaller keys are to the left and larger to the
 * right, as in any search tree, and a node with a higher number is above one with a lower number. Those
 * two rules leave only one possible shape, the one a plain search tree would have if the keys had
 * arrived in the order of their numbers. That is a random order, so the tree is low, about 2 x ln(n)
 * steps for a search on average, whatever order the keys really arrived in.
 *
 * <p>Insertion splits a part in two, the smaller and the larger keys, and removal merges two parts.
 * Both are written with a loop that goes down once.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericTreap<K extends Comparable<K>> {

    private Node<K> root;
    private int size;
    private int random = 2026;
    private final StepCounter steps = new StepCounter();

    public Node<K> root() {
        return root;
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Is the key in the treap? Best O(1), average O(log n), worst O(n), which takes very unlucky draws. */
    public boolean contains(K key) {
        Node<K> node = root;
        while (node != null) {
            int c = compare(key, node.key);
            if (c == 0) {
                return true;
            }
            node = c < 0 ? node.left : node.right;
        }
        return false;
    }

    /** Insertion, with a number drawn at random. Average O(log n), worst O(n). @return false if the key was there */
    public boolean insert(K key) {
        random ^= random << 13;                 // xorshift: a small generator of random-looking numbers
        random ^= random >>> 17;
        random ^= random << 5;
        return insert(key, random & Integer.MAX_VALUE);
    }

    /** Insertion, with a number that the caller has drawn. */
    public boolean insert(K key, int draw) {
        if (contains(key)) {
            return false;
        }
        Node<K> fresh = new Node<>(key, draw);
        Node<K> above = null;
        Node<K> node = root;
        boolean left = false;
        while (node != null && node.draw >= draw) {     // these stay above the new node
            above = node;
            left = compare(key, node.key) < 0;
            node = left ? node.left : node.right;
        }
        split(node, fresh);
        hang(above, left, fresh);
        size++;
        return true;
    }

    /** Removal: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). @return false if the key was not there */
    public boolean remove(K key) {
        Node<K> above = null;
        Node<K> node = root;
        boolean left = false;
        while (node != null) {
            int c = compare(key, node.key);
            if (c == 0) {
                break;
            }
            above = node;
            left = c < 0;
            node = left ? node.left : node.right;
        }
        if (node == null) {
            return false;
        }
        merge(above, left, node.left, node.right);
        size--;
        return true;
    }

    /** Every key in order, by an in-order walk. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        // While a node has a left side, that side's largest node is made to point back at it. The walk
        // comes back along that pointer and takes it away again, so it needs no stack.
        Node<K> node = root;
        while (node != null) {
            if (node.left != null) {
                Node<K> back = node.left;
                while (back.right != null && back.right != node) {
                    back = back.right;
                }
                if (back.right == null) {
                    back.right = node;
                    node = node.left;
                    continue;
                }
                back.right = null;
            }
            out.append(out.length() > 0 ? ", " : "").append(node.key);
            node = node.right;
        }
        return out.toString();
    }

    private int compare(K a, K b) {
        steps.compare();
        return a.compareTo(b);
    }

    /** Hangs a part below a node, or makes it the whole treap when there is no node above. */
    private void hang(Node<K> above, boolean left, Node<K> part) {
        if (above == null) {
            root = part;
        } else if (left) {
            above.left = part;
        } else {
            above.right = part;
        }
    }

    /** Splits a part: the keys smaller than the new node's go on its left, and the larger on its right. */
    private void split(Node<K> part, Node<K> fresh) {
        Node<K> lastSmaller = fresh;
        Node<K> lastLarger = fresh;
        Node<K> node = part;
        while (node != null) {
            if (compare(fresh.key, node.key) > 0) {     // the node and its left side are smaller
                hang(lastSmaller, lastSmaller == fresh, node);
                lastSmaller = node;
                node = node.right;
            } else {
                hang(lastLarger, lastLarger != fresh, node);
                lastLarger = node;
                node = node.left;
            }
        }
        hang(lastSmaller, lastSmaller == fresh, null);
        hang(lastLarger, lastLarger != fresh, null);
    }

    /** Merges two parts below a node, where every key of the first is smaller than every key of the second. */
    private void merge(Node<K> top, boolean onLeft, Node<K> first, Node<K> second) {
        Node<K> above = top;
        boolean left = onLeft;
        Node<K> smaller = first;
        Node<K> larger = second;
        while (smaller != null && larger != null) {
            if (smaller.draw > larger.draw) {
                hang(above, left, smaller);
                above = smaller;
                left = false;
                smaller = smaller.right;
            } else {
                hang(above, left, larger);
                above = larger;
                left = true;
                larger = larger.left;
            }
        }
        hang(above, left, smaller == null ? larger : smaller);
    }
}
