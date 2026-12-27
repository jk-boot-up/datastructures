package com.jk.explore.redblacktreegeneric;

/**
 * A red-black tree: a binary search tree that colours its nodes to keep itself from growing too high.
 *
 * <p>Two rules hold at all times. A red node never has a red node directly below it. And every way down
 * from the root to an empty place passes the same number of black nodes. The shortest way possible is
 * all black, and the longest has a red node after every black one, so no way is more than twice as long
 * as another, and the tree never has more than 2 x log2(n + 1) rows.
 *
 * <p>Insertion adds a red node, which can only break the first rule. Removing a black node breaks the
 * second. Both are put right on the way back up, by changing colours and by turning a part.
 * Written with loops, the path down must be remembered, so that it can be followed back up.
 *
 * @param <K> the type of the keys, which must have an order
 */
public final class GenericRedBlackTree<K extends Comparable<K>> {

    /** More rows than any tree with an int number of keys can have. */
    private static final int MOST_ROWS = 64;

    private Node<K> root;
    private int size;
    /** During a removal: the part just worked on has one black node too few on every way down. */
    private boolean blackMissing;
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

    /** Insertion: a red node where the search ends, then the path is put right. O(log n). @return false if the key was there */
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
        Node<K> below = new Node<>(key);
        while (!path.isEmpty()) {
            boolean left = path.lastWentLeft();
            below = separateReds(linked(path.removeLast(), left, below));
        }
        root = below;
        root.red = false;                       // one more black node on every way down, so the rules hold
        return true;
    }

    /**
     * Removal: a node with two sides takes the next larger key, whose old node is removed instead. Then
     * the path is put right if a black node was lost. O(log n). @return false if the key was not there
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
        Node<K> below = takeOut(node);
        while (!path.isEmpty()) {
            boolean left = path.lastWentLeft();
            Node<K> above = linked(path.removeLast(), left, below);
            below = blackMissing ? restoreBlack(above, left) : above;
        }
        root = below;
        if (root != null) {
            root.red = false;
        }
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

    private static <K extends Comparable<K>> boolean isRed(Node<K> node) {
        return node != null && node.red;
    }

    private static <K extends Comparable<K>> boolean hasRedBelow(Node<K> node) {
        return isRed(node.left) || isRed(node.right);
    }

    /** Turns a part: to the left, its right node comes up and its top goes down on the left; or the other way round. */
    private Node<K> turned(Node<K> node, boolean toTheLeft) {
        steps.turn();
        Node<K> up;
        if (toTheLeft) {
            up = node.right;
            node.right = up.left;
            up.left = node;
        } else {
            up = node.left;
            node.left = up.right;
            up.right = node;
        }
        return up;
    }

    /** Puts a black node right when there are two reds in a row below it. O(1). @return the top of the part */
    private Node<K> separateReds(Node<K> node) {
        boolean onLeft = isRed(node.left) && hasRedBelow(node.left);
        boolean onRight = isRed(node.right) && hasRedBelow(node.right);
        if (node.red || !onLeft && !onRight) {
            return node;
        }
        if (isRed(node.left) && isRed(node.right)) {
            node.left.red = false;              // the black moves down one row, to both sides
            node.right.red = false;
            node.red = true;
            return node;
        }
        if (onLeft && isRed(node.left.right)) {
            node.left = turned(node.left, true);        // the second red is on the inside: turn it outside first
        } else if (onRight && isRed(node.right.left)) {
            node.right = turned(node.right, false);
        }
        Node<K> up = turned(node, onRight);
        up.red = false;
        node.red = true;
        return up;
    }

    /** Removes a node that has at most one side. @return that side, and notes in blackMissing if a black was lost */
    private Node<K> takeOut(Node<K> node) {
        size--;
        Node<K> rest = node.left != null ? node.left : node.right;
        blackMissing = !node.red && rest == null;
        if (rest != null) {
            rest.red = false;                   // a single node on one side is always red: it becomes the lost black
        }
        return rest;
    }

    /** One side of a node has a black too few: finds one on the other side, or passes the lack up. O(1). */
    private Node<K> restoreBlack(Node<K> node, boolean onLeft) {
        Node<K> other = onLeft ? node.right : node.left;
        if (other.red) {                        // turn the red one up, so that the other side is black
            other.red = false;
            node.red = true;
            Node<K> up = turned(node, onLeft);
            return linked(up, onLeft, restoreBlack(node, onLeft));
        }
        if (!hasRedBelow(other)) {              // take a black from the other side too
            other.red = true;
            blackMissing = !node.red;           // a red top can turn black to make up for it
            node.red = false;
            return node;
        }
        if (!isRed(onLeft ? other.right : other.left)) {
            other = turned(other, !onLeft);     // the red one is on the inside: turn it outside first
            linked(node, !onLeft, other);
        }
        Node<K> up = turned(node, onLeft);
        up.red = node.red;
        up.left.red = false;
        up.right.red = false;
        blackMissing = false;
        return up;
    }

    private Node<K> linked(Node<K> node, boolean left, Node<K> below) {
        if (left) {
            node.left = below;
        } else {
            node.right = below;
        }
        return node;
    }
}
