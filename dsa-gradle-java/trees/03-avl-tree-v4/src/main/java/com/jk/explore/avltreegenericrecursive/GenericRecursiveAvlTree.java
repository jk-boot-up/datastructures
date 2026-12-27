package com.jk.explore.avltreegenericrecursive;

/**
 * An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors,
 * Adelson-Velsky and Landis.
 *
 * <p>At every node the left and right sides may differ in height by one row at most. An insertion or a
 * removal can break that rule only on the path it took, so on the way back up each node on the path is
 * checked, and turned if one side has become two rows higher. The tree therefore never has more than
 * about 1.44 x log2(n) rows, whatever order the keys arrive in.
 *
 * <p>Written recursively, the way back up costs nothing extra: each call checks its own node after the
 * call below it returns.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRecursiveAvlTree<K extends Comparable<K>> {

    private Node<K> root;
    private int size;
    private final StepCounter steps = new StepCounter();

    public Node<K> root() {
        return root;
    }

    public int size() {
        return size;
    }

    /** The number of rows. O(1), since every node knows its own. */
    public int height() {
        return height(root);
    }

    public StepCounter steps() {
        return steps;
    }

    /** Is the key in the tree? Best O(1), average and worst O(log n). */
    public boolean contains(K key) {
        return contains(root, key);
    }

    /** Insertion: as in any search tree, then the path is checked. O(log n). @return false if the key was there */
    public boolean insert(K key) {
        int before = size;
        root = insert(root, key);
        return size > before;
    }

    /**
     * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
     * removed instead. Then the path is checked. O(log n). @return false if the key was not there
     */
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

    private static <K extends Comparable<K>> int height(Node<K> node) {
        return node == null ? 0 : node.height;
    }

    private static <K extends Comparable<K>> void measure(Node<K> node) {
        int left = height(node.left);
        int right = height(node.right);
        node.height = 1 + (left > right ? left : right);
    }

    /** Makes a part even again when one side is two rows higher than the other. O(1). @return its top node */
    private Node<K> even(Node<K> node) {
        int difference = height(node.left) - height(node.right);
        if (difference > 1) {
            if (height(node.left.left) < height(node.left.right)) {
                node.left = turnLeft(node.left);        // the extra row is on the inside: turn it outside first
            }
            return turnRight(node);
        }
        if (difference < -1) {
            if (height(node.right.right) < height(node.right.left)) {
                node.right = turnRight(node.right);
            }
            return turnLeft(node);
        }
        measure(node);
        return node;
    }

    /** The left node comes up, and the top node goes down on its right. The order of the keys stays the same. */
    private Node<K> turnRight(Node<K> node) {
        steps.turn();
        Node<K> up = node.left;
        node.left = up.right;
        up.right = node;
        measure(node);
        measure(up);
        return up;
    }

    /** The right node comes up, and the top node goes down on its left. */
    private Node<K> turnLeft(Node<K> node) {
        steps.turn();
        Node<K> up = node.right;
        node.right = up.left;
        up.left = node;
        measure(node);
        measure(up);
        return up;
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

    /** Inserts below a node. @return the top node of the part, which a turn may have changed */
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
            top = even(node);
        }
        steps.exit();
        return top;
    }

    private Node<K> remove(Node<K> node, K key) {
        steps.enter();
        Node<K> top = node;
        if (node != null) {
            int c = compare(key, node.key);
            if (c == 0 && (node.left == null || node.right == null)) {
                top = node.left == null ? node.right : node.left;
                size--;
            } else {
                if (c < 0) {
                    node.left = remove(node.left, key);
                } else if (c > 0) {
                    node.right = remove(node.right, key);
                } else {
                    Node<K> next = node.right;
                    while (next.left != null) {
                        next = next.left;
                    }
                    node.key = next.key;
                    node.right = remove(node.right, next.key);
                }
                top = even(node);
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
