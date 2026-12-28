package com.jk.explore.intervaltreerecursive;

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
 * <p>Written recursively, one call for each row.
 */
public final class RecursiveIntervalTree {

    private Node root;
    private int size;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds an interval. Average O(log n), worst O(n). @return false if the same one was there */
    public boolean insert(int start, int end) {
        check(start, end);
        int before = size;
        root = insert(root, start, end);
        return size > before;
    }

    private Node insert(Node node, int start, int end) {
        steps.enter();
        Node top = node;
        if (node == null) {
            top = new Node(start, end);
            size++;
        } else {
            int c = order(start, end, node);
            if (c < 0) {
                node.left = insert(node.left, start, end);
            } else if (c > 0) {
                node.right = insert(node.right, start, end);
            }
            tidy(node);
        }
        steps.exit();
        return top;
    }

    /** Takes an interval out. Average O(log n), worst O(n). @return false if it was not there */
    public boolean remove(int start, int end) {
        int before = size;
        root = remove(root, start, end);
        return size < before;
    }

    private Node remove(Node node, int start, int end) {
        if (node == null) {
            return null;
        }
        steps.enter();
        Node top = node;
        int c = order(start, end, node);
        if (c < 0) {
            node.left = remove(node.left, start, end);
        } else if (c > 0) {
            node.right = remove(node.right, start, end);
        } else if (node.left == null || node.right == null) {
            top = node.left == null ? node.right : node.left;
            size--;
        } else {                                // two sides: the next interval takes this place
            Node next = node.right;
            while (next.left != null) {
                next = next.left;
            }
            node.start = next.start;
            node.end = next.end;
            node.right = remove(node.right, next.start, next.end);
        }
        tidy(node);
        steps.exit();
        return top;
    }

    /** Some interval that clashes with this one, or null when the time is free. Average O(log n), worst O(n). */
    public Node anyClash(int start, int end) {
        check(start, end);
        return anyClash(root, start, end);
    }

    private Node anyClash(Node node, int start, int end) {
        if (node == null) {
            return null;
        }
        steps.enter();
        steps.look();
        Node found = node;
        if (!clash(node, start, end)) {
            found = anyClash(endsAfter(node.left, start) ? node.left : node.right, start, end);
        }
        steps.exit();
        return found;
    }

    /** All intervals that clash with this one, in order, separated by commas. Average O(k x log n) for k of them, worst O(n). */
    public String clashes(int start, int end) {
        check(start, end);
        StringBuilder out = new StringBuilder();
        clashes(root, start, end, out);
        return out.toString();
    }

    private void clashes(Node node, int start, int end, StringBuilder out) {
        if (!endsAfter(node, start)) {          // base case: everything here has ended by then
            return;
        }
        steps.enter();
        clashes(node.left, start, end, out);
        if (compare(node.start, end) < 0) {
            if (clash(node, start, end)) {
                list(node, out);
            }
            clashes(node.right, start, end, out);
        }
        steps.exit();
    }

    private void list(Node node, StringBuilder out) {
        out.append(out.length() > 0 ? ", " : "").append(node.start).append('-').append(node.end);
    }

    /** Works out a node's latest end from its own and those of the two nodes below it. */
    private void tidy(Node node) {
        node.latest = node.end;
        if (endsAfter(node.left, node.latest)) {
            node.latest = node.left.latest;
        }
        if (endsAfter(node.right, node.latest)) {
            node.latest = node.right.latest;
        }
    }

    private boolean endsAfter(Node node, int time) {
        return node != null && compare(node.latest, time) > 0;
    }

    private boolean clash(Node node, int start, int end) {
        return compare(node.start, end) < 0 && compare(start, node.end) < 0;
    }

    /** By start, and by end when the starts are equal. */
    private int order(int start, int end, Node node) {
        int c = compare(start, node.start);
        return c != 0 ? c : compare(end, node.end);
    }

    private int compare(int a, int b) {
        return Integer.compare(a, b);
    }

    private void check(int start, int end) {
        if (compare(start, end) >= 0) {
            throw new IllegalArgumentException("an interval must start before it ends: " + start + "-" + end);
        }
    }
}
