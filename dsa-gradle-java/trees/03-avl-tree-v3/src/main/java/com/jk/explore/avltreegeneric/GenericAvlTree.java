package com.jk.explore.avltreegeneric;

/**
 * An AVL tree: a binary search tree that keeps itself even. Its name comes from its two inventors,
 * Adelson-Velsky and Landis.
 *
 * <p>At every node the left and right sides may differ in height by one row at most. An insertion or a
 * removal can break that rule only on the path it took, so on the way back up each node on the path is
 * checked, and turned if one side has become two rows higher. The tree therefore never has more than
 * about 1.44 x log2(n) rows, whatever order the keys arrive in.
 *
 * <p>Written with loops, the path must be remembered, so that it can be followed back up.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericAvlTree<K extends Comparable<K>> {

    /** More rows than any tree with an int number of keys can have. */
    private static final int MOST_ROWS = 48;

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

    /** Insertion: as in any search tree, then the path is checked. O(log n). @return false if the key was there */
    public boolean insert(K key) {
        Path<K> path = new Path<>(MOST_ROWS);
        Node<K> node = root;
        while (node != null) {
            int c = compare(key, node.key);
            if (c == 0) {
                return false;
            }
            path.add(node, c < 0);
            node = c < 0 ? node.left : node.right;
        }
        size++;
        root = backUp(path, new Node<>(key));
        return true;
    }

    /**
     * Removal: as in any search tree, a node with two sides takes the next larger key, whose old node is
     * removed instead. Then the path is checked. O(log n). @return false if the key was not there
     */
    public boolean remove(K key) {
        Path<K> path = new Path<>(MOST_ROWS);
        Node<K> node = root;
        while (node != null) {
            int c = compare(key, node.key);
            if (c == 0) {
                break;
            }
            path.add(node, c < 0);
            node = c < 0 ? node.left : node.right;
        }
        if (node == null) {
            return false;
        }
        if (node.left != null && node.right != null) {
            path.add(node, false);
            Node<K> next = node.right;
            while (next.left != null) {
                path.add(next, true);
                next = next.left;
            }
            node.key = next.key;
            node = next;                        // this one has nothing on its left
        }
        size--;
        root = backUp(path, node.left != null ? node.left : node.right);
        return true;
    }

    /** Every key in order, by an in-order walk. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        Path<K> waiting = new Path<>(MOST_ROWS);
        Node<K> node = root;
        while (node != null || !waiting.isEmpty()) {
            while (node != null) {
                waiting.add(node, true);
                node = node.left;
            }
            node = waiting.removeLast();
            out.append(out.length() > 0 ? ", " : "").append(node.key);
            node = node.right;
        }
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

    /** Follows a path back up, linking in the part below and making each node even. @return the new root */
    private Node<K> backUp(Path<K> path, Node<K> part) {
        Node<K> below = part;
        while (!path.isEmpty()) {
            boolean left = path.lastWentLeft();
            Node<K> node = path.removeLast();
            if (left) {
                node.left = below;
            } else {
                node.right = below;
            }
            below = even(node);
        }
        return below;
    }
}
