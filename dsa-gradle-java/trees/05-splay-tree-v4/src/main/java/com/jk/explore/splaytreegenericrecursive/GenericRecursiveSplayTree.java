package com.jk.explore.splaytreegenericrecursive;

/**
 * A splay tree: a binary search tree that brings every key it is asked for to the top.
 *
 * <p>Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up
 * by turning the nodes on its path two at a time, which also brings everything else on that path to
 * about half its depth. One search can still take n steps, but m searches together never take more than
 * about m x log2(n), because a long path is cut in half by using it.
 *
 * <p>Written recursively: bring the key to the top of the part two rows down, then turn it up twice.
 * One call handles two rows, and since the tree may be n rows high, the call stack can overflow.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRecursiveSplayTree<K extends Comparable<K>> {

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

    /** Is the key in the tree? It comes to the top, or else a neighbour does. Best O(1), average O(log n), worst O(n). */
    public boolean contains(K key) {
        root = splay(root, key);
        return root != null && root.key.compareTo(key) == 0;
    }

    /** Insertion: a neighbour comes to the top, and the new key goes above it. Average O(log n), worst O(n). @return false if it was there */
    public boolean insert(K key) {
        if (contains(key)) {
            return false;
        }
        Node<K> node = new Node<>(key);
        if (root != null && key.compareTo(root.key) < 0) {
            node.left = root.left;
            node.right = root;
            root.left = null;
        } else if (root != null) {
            node.left = root;
            node.right = root.right;
            root.right = null;
        }
        root = node;
        size++;
        return true;
    }

    /** Removal: the key comes to the top, is taken off, and its two sides are joined. Average O(log n), worst O(n). @return false if it was not there */
    public boolean remove(K key) {
        if (!contains(key)) {
            return false;
        }
        Node<K> larger = root.right;
        root = splay(root.left, key);           // the largest of the smaller keys, with nothing on its right
        if (root == null) {
            root = larger;
        } else {
            root.right = larger;
        }
        size--;
        return true;
    }

    /** Every key in order, by an in-order walk. O(n). */
    @Override
    public String toString() {
        StringBuilder out = new StringBuilder();
        inOrder(root, out);
        return out.toString();
    }

    /** The left node comes up, and the top node goes down on its right. */
    private Node<K> turnRight(Node<K> node) {
        steps.turn();
        Node<K> up = node.left;
        node.left = up.right;
        up.right = node;
        return up;
    }

    /** The right node comes up, and the top node goes down on its left. */
    private Node<K> turnLeft(Node<K> node) {
        steps.turn();
        Node<K> up = node.right;
        node.right = up.left;
        up.left = node;
        return up;
    }

    /** Brings a key, or the last one on the way to it, to the top of a part. @return the new top */
    private Node<K> splay(Node<K> node, K key) {
        steps.enter();
        Node<K> top = node;
        int c = node == null ? 0 : key.compareTo(node.key);
        if (c < 0 && node.left != null) {
            int d = key.compareTo(node.left.key);
            if (d < 0) {                        // twice to the left: turn the top one first
                node.left.left = splay(node.left.left, key);
                top = turnRight(node);
            } else if (d > 0) {                 // left, then right: turn the lower one first
                node.left.right = splay(node.left.right, key);
                if (node.left.right != null) {
                    node.left = turnLeft(node.left);
                }
            }
            if (top.left != null) {
                top = turnRight(top);
            }
        } else if (c > 0 && node.right != null) {
            int d = key.compareTo(node.right.key);
            if (d > 0) {
                node.right.right = splay(node.right.right, key);
                top = turnLeft(node);
            } else if (d < 0) {
                node.right.left = splay(node.right.left, key);
                if (node.right.left != null) {
                    node.right = turnRight(node.right);
                }
            }
            if (top.right != null) {
                top = turnLeft(top);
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
