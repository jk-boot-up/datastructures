package com.jk.explore.treapgenericrecursive;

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
 * Both are written recursively, one call for each row.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRecursiveTreap<K extends Comparable<K>> {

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
        return contains(root, key);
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
        root = insert(root, fresh);
        size++;
        return true;
    }

    /** Removal: the two sides of the node are merged, and take its place. Average O(log n), worst O(n). @return false if the key was not there */
    public boolean remove(K key) {
        int before = size;
        root = remove(root, key);
        return size < before;
    }

    /** Every key in order, by an in-order walk. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        inOrder(root, out);
        return out.toString();
    }

    private int compare(K a, K b) {
        steps.compare();
        return a.compareTo(b);
    }

    private boolean contains(Node<K> node, K key) {
        steps.enter();
        boolean found = false;                  // base case: an empty part holds nothing
        if (node != null) {
            int c = compare(key, node.key);
            found = c == 0 || contains(c < 0 ? node.left : node.right, key);
        }
        steps.exit();
        return found;
    }

    /** Puts a new node into a part. @return the top node of the part */
    private Node<K> insert(Node<K> node, Node<K> fresh) {
        steps.enter();
        Node<K> top = node;
        if (node == null || node.draw < fresh.draw) {
            split(node, fresh.key, fresh);      // everything here goes below the new node
            top = fresh;
        } else if (compare(fresh.key, node.key) < 0) {
            node.left = insert(node.left, fresh);
        } else {
            node.right = insert(node.right, fresh);
        }
        steps.exit();
        return top;
    }

    /** Splits a part: the keys smaller than the given one become the left side of {@code into}, the larger its right. */
    private void split(Node<K> node, K key, Node<K> into) {
        steps.enter();
        if (node == null) {
            into.left = null;
            into.right = null;
        } else if (compare(key, node.key) > 0) {
            split(node.right, key, into);       // the node and its left side are smaller; only its right is split
            node.right = into.left;
            into.left = node;
        } else {
            split(node.left, key, into);
            node.left = into.right;
            into.right = node;
        }
        steps.exit();
    }

    private Node<K> remove(Node<K> node, K key) {
        steps.enter();
        Node<K> top = node;
        if (node != null) {
            int c = compare(key, node.key);
            if (c < 0) {
                node.left = remove(node.left, key);
            } else if (c > 0) {
                node.right = remove(node.right, key);
            } else {
                top = merge(node.left, node.right);
                size--;
            }
        }
        steps.exit();
        return top;
    }

    /** Merges two parts, where every key of the first is smaller than every key of the second. @return the top node */
    private Node<K> merge(Node<K> smaller, Node<K> larger) {
        steps.enter();
        Node<K> top;
        if (smaller == null || larger == null) {
            top = smaller == null ? larger : smaller;
        } else if (smaller.draw > larger.draw) {
            smaller.right = merge(smaller.right, larger);
            top = smaller;
        } else {
            larger.left = merge(smaller, larger.left);
            top = larger;
        }
        steps.exit();
        return top;
    }

    private void inOrder(Node<K> node, StringBuilder out) {
        steps.enter();
        if (node != null) {
            inOrder(node.left, out);
            out.append(out.length() > 0 ? ", " : "").append(node.key);
            inOrder(node.right, out);
        }
        steps.exit();
    }
}
