package com.jk.explore.binarytreegeneric;

/**
 * A binary tree: every node has at most two nodes below it, a left one and a right one.
 *
 * <p>The top node is the root, and a node with nothing below it is a leaf. A list has one way to be
 * walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between
 * them, and post-order after them. Level order goes down the tree one row at a time.
 *
 * <p>The walks are written with loops, so they must remember the way back themselves: the nodes they
 * have passed wait on a stack. It never holds more nodes than the tree is high.
 *
 * @param <T> the type of the elements
 */
public final class GenericBinaryTree<T> {

    private Node<T> root;
    private final StepCounter steps = new StepCounter();
    private int mostWaiting;

    public Node<T> root() {
        return root;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The most nodes that were waiting to be come back to, in the walks since the last reset. */
    public int mostWaiting() {
        return mostWaiting;
    }

    /** Starts the tree again with one node. */
    public Node<T> setRoot(T data) {
        root = new Node<>(data);
        return root;
    }

    /** Hangs a new node on the left of a node, in place of what was there. O(1). */
    public Node<T> setLeft(Node<T> node, T data) {
        node.left = new Node<>(data);
        return node.left;
    }

    /** Hangs a new node on the right of a node, in place of what was there. O(1). */
    public Node<T> setRight(Node<T> node, T data) {
        node.right = new Node<>(data);
        return node.right;
    }

    /** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
    public String preOrder() {
        StringBuilder out = new StringBuilder();
        Waiting<T> waiting = new Waiting<>();
        if (root != null) {
            waiting.push(root);
        }
        while (!waiting.isEmpty()) {
            note(waiting.size());
            Node<T> node = waiting.pop();
            visit(node, out);
            if (node.right != null) {
                waiting.push(node.right);       // pushed first, so that it comes out after the left
            }
            if (node.left != null) {
                waiting.push(node.left);
            }
        }
        return out.toString();
    }

    /** In-order: everything on the left, then the node, then everything on its right. O(n). */
    public String inOrder() {
        StringBuilder out = new StringBuilder();
        Waiting<T> waiting = new Waiting<>();
        Node<T> node = root;
        while (node != null || !waiting.isEmpty()) {
            while (node != null) {              // as far left as possible, remembering the way
                waiting.push(node);
                node = node.left;
            }
            note(waiting.size());
            node = waiting.pop();
            visit(node, out);
            node = node.right;
        }
        return out.toString();
    }

    /** Post-order: everything on the left, everything on the right, and the node last. O(n). */
    public String postOrder() {
        StringBuilder out = new StringBuilder();
        Waiting<T> waiting = new Waiting<>();
        Node<T> node = root;
        Node<T> lastVisited = null;
        while (node != null || !waiting.isEmpty()) {
            while (node != null) {
                waiting.push(node);
                node = node.left;
            }
            note(waiting.size());
            Node<T> top = waiting.peek();
            if (top.right != null && top.right != lastVisited) {
                node = top.right;               // its right side has not been done yet
            } else {
                visit(top, out);
                lastVisited = waiting.pop();
            }
        }
        return out.toString();
    }

    /** Level order: row by row from the root down, each row from left to right. O(n). */
    public String levelOrder() {
        StringBuilder out = new StringBuilder();
        Object[] row = {root};                  // the nodes of one row, and from them the next
        while (row.length > 0 && row[0] != null) {
            Object[] next = new Object[2 * row.length];
            int n = 0;
            for (int i = 0; i < row.length && row[i] != null; i++) {
                @SuppressWarnings("unchecked")
                Node<T> node = (Node<T>) row[i];
                visit(node, out);
                if (node.left != null) {
                    next[n++] = node.left;
                }
                if (node.right != null) {
                    next[n++] = node.right;
                }
            }
            row = trimmed(next, n);
        }
        return out.toString();
    }

    /** The number of nodes. O(n). */
    public int size() {
        return measure()[0];
    }

    /** The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). */
    public int height() {
        return measure()[1];
    }

    /** Search: the node that holds an element, or null. Nothing says which way to go, so O(n). */
    public Node<T> find(T data) {
        Waiting<T> waiting = new Waiting<>();
        if (root != null) {
            waiting.push(root);
        }
        while (!waiting.isEmpty()) {
            Node<T> node = waiting.pop();
            steps.visit();
            if (node.data.equals(data)) {
                return node;
            }
            if (node.right != null) {
                waiting.push(node.right);
            }
            if (node.left != null) {
                waiting.push(node.left);
            }
        }
        return null;
    }

    private void visit(Node<T> node, StringBuilder out) {
        steps.visit();
        out.append(out.length() > 0 ? ", " : "").append(node.data);
    }

    private void note(int waiting) {
        if (waiting > mostWaiting) {
            mostWaiting = waiting;
        }
    }

    /** Goes down the tree row by row. @return the number of nodes, and the number of rows */
    private int[] measure() {
        int nodes = 0;
        int rows = 0;
        Object[] row = {root};
        while (row.length > 0 && row[0] != null) {
            Object[] next = new Object[2 * row.length];
            int n = 0;
            for (int i = 0; i < row.length; i++) {
                @SuppressWarnings("unchecked")
                Node<T> node = (Node<T>) row[i];
                nodes++;
                if (node.left != null) {
                    next[n++] = node.left;
                }
                if (node.right != null) {
                    next[n++] = node.right;
                }
            }
            row = trimmed(next, n);
            rows++;
        }
        return new int[] {nodes, rows};
    }

    /** The first n places of an array, as an array of their own. */
    private static Object[] trimmed(Object[] full, int n) {
        Object[] exact = new Object[n];
        for (int i = 0; i < n; i++) {
            exact[i] = full[i];
        }
        return exact;
    }
}
