package com.jk.explore.binarysearchtreegenericrecursive;

/**
 * A binary search tree: a binary tree kept in order, smaller keys to the left and larger to the right.
 *
 * <p>Comparing a key with one node says which side it must be on, so a search goes down one path and
 * never looks at the rest. That takes as many steps as the tree is high: about log2(n) when the keys
 * arrive in a mixed order, but n when they arrive sorted, because then every key goes to the same side.
 *
 * <p>Each side of a node is a smaller search tree, so every operation is written recursively: compare,
 * then do the same in the left or the right part. A change returns the part's new top node, which the
 * caller links in.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRecursiveBinarySearchTree<K extends Comparable<K>> {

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
        return contains(root, key);
    }

    /** Insertion: the search shows the empty place where the key belongs. Average O(log n), worst O(n). @return false if it was there */
    public boolean insert(K key) {
        int before = size;
        root = insert(root, key);
        return size > before;
    }

    /**
     * Deletion. A node with one side empty is replaced by its other side. A node with two sides takes
     * the next larger key, the smallest on its right, and that key's old node is removed instead.
     * Average O(log n), worst O(n). @return false if the key was not there
     */
    public boolean remove(K key) {
        int before = size;
        root = remove(root, key);
        return size < before;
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
        inOrder(root, out);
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

    /** Inserts below a node. @return the top node of the part, which is new when the part was empty */
    private Node<K> insert(Node<K> node, K key) {
        steps.enter();
        Node<K> top = node;
        if (node == null) {
            top = new Node<>(key);
            size++;
        } else {
            int c = compare(key, node.key);
            if (c < 0) {
                node.left = insert(node.left, key);
            } else if (c > 0) {
                node.right = insert(node.right, key);
            }
        }
        steps.exit();
        return top;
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
            } else if (node.left == null || node.right == null) {
                top = node.left == null ? node.right : node.left;
                size--;
            } else {
                Node<K> next = node.right;
                while (next.left != null) {
                    next = next.left;
                }
                node.key = next.key;
                node.right = remove(node.right, next.key);
            }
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
