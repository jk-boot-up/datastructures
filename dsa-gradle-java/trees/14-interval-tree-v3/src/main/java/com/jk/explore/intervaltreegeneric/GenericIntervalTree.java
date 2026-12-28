package com.jk.explore.intervaltreegeneric;

/**
 * An interval tree: a search tree ordered by the start of each interval, where every node also knows the
 * latest end in its part of the tree.
 *
 * <p>The latest end is what makes it quick. When everything in a part has ended before the time in
 * question, that whole part can be left out. An interval does not include its end, so one that ends at
 * 10 and one that starts at 10 do not clash.
 *
 * <p>This tree does not balance itself, so intervals that arrive in order make a line. The turns of an
 * AVL tree or a red-black tree can be added; a turned node works out its latest end again.
 *
 * <p>Written with loops. Each node knows the node above it, so a loop can also go back up.
 *
 * @param <K> the type of the starts and ends, which must have an order
 */
public final class GenericIntervalTree<K extends Comparable<K>> {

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

    /** Adds an interval. Average O(log n), worst O(n). @return false if the same one was there */
    public boolean insert(K start, K end) {
        check(start, end);
        Node<K> above = null;
        Node<K> node = root;
        int c = 0;
        while (node != null) {
            c = order(start, end, node);
            if (c == 0) {
                return false;
            }
            above = node;
            node = c < 0 ? node.left : node.right;
        }
        Node<K> fresh = new Node<>(start, end);
        fresh.above = above;
        if (above == null) {
            root = fresh;
        } else if (c < 0) {
            above.left = fresh;
        } else {
            above.right = fresh;
        }
        tidyFrom(above);
        size++;
        return true;
    }

    /** Takes an interval out. Average O(log n), worst O(n). @return false if it was not there */
    public boolean remove(K start, K end) {
        Node<K> node = root;
        while (node != null) {
            int c = order(start, end, node);
            if (c == 0) {
                break;
            }
            node = c < 0 ? node.left : node.right;
        }
        if (node == null) {
            return false;
        }
        if (node.left != null && node.right != null) {      // two sides: the next interval takes this place
            Node<K> next = node.right;
            while (next.left != null) {
                next = next.left;
            }
            node.start = next.start;
            node.end = next.end;
            node = next;
        }
        Node<K> below = node.left == null ? node.right : node.left;
        Node<K> above = node.above;
        if (below != null) {
            below.above = above;
        }
        if (above == null) {
            root = below;
        } else if (above.left == node) {
            above.left = below;
        } else {
            above.right = below;
        }
        tidyFrom(above);
        size--;
        return true;
    }

    /** Some interval that clashes with this one, or null when the time is free. Average O(log n), worst O(n). */
    public Node<K> anyClash(K start, K end) {
        check(start, end);
        Node<K> node = root;
        while (node != null) {
            steps.look();
            if (clash(node, start, end)) {
                break;
            }
            // Something on the left ends late enough. If it does not clash, it starts too late, and so does all on the right.
            node = endsAfter(node.left, start) ? node.left : node.right;
        }
        return node;
    }

    /** All intervals that clash with this one, in order, separated by commas. Average O(k x log n) for k of them, worst O(n). */
    public String clashes(K start, K end) {
        check(start, end);
        StringBuilder out = new StringBuilder();
        Node<K> node = endsAfter(root, start) ? first(root, start) : null;
        while (node != null && compare(node.start, end) < 0) {
            if (clash(node, start, end)) {
                list(node, out);
            }
            if (endsAfter(node.right, start)) {
                node = first(node.right, start);
            } else {                            // up, until we come from the left
                while (node.above != null && node == node.above.right) {
                    node = node.above;
                }
                node = node.above;
            }
        }
        return out.toString();
    }

    /** The first node of a part, leaving out all that has ended by the start. */
    private Node<K> first(Node<K> part, K start) {
        Node<K> node = part;
        while (endsAfter(node.left, start)) {
            node = node.left;
        }
        return node;
    }

    private void tidyFrom(Node<K> node) {
        for (Node<K> n = node; n != null; n = n.above) {
            tidy(n);
        }
    }

    private void list(Node<K> node, StringBuilder out) {
        out.append(out.length() > 0 ? ", " : "").append(node.start).append('-').append(node.end);
    }

    /** Works out a node's latest end from its own and those of the two nodes below it. */
    private void tidy(Node<K> node) {
        node.latest = node.end;
        if (endsAfter(node.left, node.latest)) {
            node.latest = node.left.latest;
        }
        if (endsAfter(node.right, node.latest)) {
            node.latest = node.right.latest;
        }
    }

    private boolean endsAfter(Node<K> node, K time) {
        return node != null && compare(node.latest, time) > 0;
    }

    private boolean clash(Node<K> node, K start, K end) {
        return compare(node.start, end) < 0 && compare(start, node.end) < 0;
    }

    /** By start, and by end when the starts are equal. */
    private int order(K start, K end, Node<K> node) {
        int c = compare(start, node.start);
        return c != 0 ? c : compare(end, node.end);
    }

    private int compare(K a, K b) {
        return a.compareTo(b);
    }

    private void check(K start, K end) {
        if (compare(start, end) >= 0) {
            throw new IllegalArgumentException("an interval must start before it ends: " + start + "-" + end);
        }
    }
}
