package com.jk.explore.splaytreegeneric;

/**
 * A splay tree: a binary search tree that brings every key it is asked for to the top.
 *
 * <p>Keys that are asked for often therefore stay near the top, and are found quickly. The key comes up
 * by turning the nodes on its path two at a time, which also brings everything else on that path to
 * about half its depth. One search can still take n steps, but m searches together never take more than
 * about m x log2(n), because a long path is cut in half by using it.
 *
 * <p>Written with one loop on the way down: the tree is taken apart into the keys that are smaller and
 * the keys that are larger, and put together again below the key sought.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericSplayTree<K extends Comparable<K>> {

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
    private Node<K> splay(Node<K> part, K key) {
        if (part == null) {
            return null;
        }
        Node<K> ends = new Node<>(null);             // collects the smaller keys on its right, the larger on its left
        Node<K> lastSmaller = ends;
        Node<K> lastLarger = ends;
        Node<K> node = part;
        while (true) {
            int c = key.compareTo(node.key);
            if (c < 0 && node.left != null) {
                if (key.compareTo(node.left.key) < 0) {
                    node = turnRight(node);     // twice to the left: this turn is what halves the path
                    if (node.left == null) {
                        break;
                    }
                }
                lastLarger.left = node;         // the node and its right side are larger than the key
                lastLarger = node;
                node = node.left;
            } else if (c > 0 && node.right != null) {
                if (key.compareTo(node.right.key) > 0) {
                    node = turnLeft(node);
                    if (node.right == null) {
                        break;
                    }
                }
                lastSmaller.right = node;
                lastSmaller = node;
                node = node.right;
            } else {
                break;
            }
        }
        lastSmaller.right = node.left;
        lastLarger.left = node.right;
        node.left = ends.right;
        node.right = ends.left;
        return node;
    }
}
