package com.jk.explore.binarysearchtreegeneric;

/**
 * A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.
 *
 * <p>Comparing a key with one node says which side it must be on, so a search goes down one path and
 * never looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys
 * arrive in a mixed order, but n when they arrive sorted, because then every key goes to the same side.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericBinarySearchTree<K extends Comparable<K>> {

    private Node<K> root;
    private int size;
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

    /** Is the key in the tree? Best O(1), average O(log n), worst O(n). */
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

    /** Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). @return false if it was there */
    public boolean insert(K key) {
        if (root == null) {
            root = new Node<>(key);
            size++;
            return true;
        }
        Node<K> node = root;
        while (true) {
            int c = compare(key, node.key);
            if (c == 0) {
                return false;
            }
            Node<K> next = c < 0 ? node.left : node.right;
            if (next == null) {
                if (c < 0) {
                    node.left = new Node<>(key);
                } else {
                    node.right = new Node<>(key);
                }
                size++;
                return true;
            }
            node = next;
        }
    }

    /**
     * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes
     * the next larger key, the smallest on its right, and that key's old node is removed instead.
     * Average O(log n), worst O(n). @return false if the key was not there
     */
    public boolean remove(K key) {
        Node<K> above = null;
        Node<K> node = root;
        while (node != null) {
            int c = compare(key, node.key);
            if (c == 0) {
                break;
            }
            above = node;
            node = c < 0 ? node.left : node.right;
        }
        if (node == null) {
            return false;
        }
        if (node.left != null && node.right != null) {
            Node<K> next = node.right;
            above = node;
            while (next.left != null) {
                above = next;
                next = next.left;
            }
            node.key = next.key;
            node = next;                        // this one has nothing on its left
        }
        Node<K> rest = node.left != null ? node.left : node.right;
        if (above == null) {
            root = rest;
        } else if (above.left == node) {
            above.left = rest;
        } else {
            above.right = rest;
        }
        size--;
        return true;
    }

    /** The smallest key: as far left as possible. O(height). */
    public K min() {
        Node<K> node = checkedRoot();
        while (node.left != null) {
            node = node.left;
        }
        return node.key;
    }

    /** The largest key: as far right as possible. O(height). */
    public K max() {
        Node<K> node = checkedRoot();
        while (node.right != null) {
            node = node.right;
        }
        return node.key;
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

    private Node<K> checkedRoot() {
        if (root == null) {
            throw new IllegalStateException("the tree is empty");
        }
        return root;
    }

    private int compare(K a, K b) {
        steps.compare();
        return a.compareTo(b);
    }
}
