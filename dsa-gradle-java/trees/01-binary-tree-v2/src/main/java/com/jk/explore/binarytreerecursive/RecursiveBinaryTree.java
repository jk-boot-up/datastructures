package com.jk.explore.binarytreerecursive;

/**
 * A binary tree: every node has at most two nodes below it, a left one and a right one.
 *
 * <p>The top node is the root, and a node with nothing below it is a leaf. A list has one way to be
 * walked; a tree has several. Pre-order visits a node before the two parts below it, in-order between
 * them, and post-order after them. Level order goes down the tree one row at a time.
 *
 * <p>Each part below a node is a smaller tree, so every walk is written recursively: do the left
 * part, do the right part, and visit the node before, between or after. The call stack remembers the
 * way back, which takes as many frames as the tree is high.
 */
public final class RecursiveBinaryTree {

    private Node root;
    private final StepCounter steps = new StepCounter();

    public Node root() {
        return root;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Starts the tree again with one node. */
    public Node setRoot(String data) {
        root = new Node(data);
        return root;
    }

    /** Hangs a new node on the left of a node, in place of what was there. O(1). */
    public Node setLeft(Node node, String data) {
        node.left = new Node(data);
        return node.left;
    }

    /** Hangs a new node on the right of a node, in place of what was there. O(1). */
    public Node setRight(Node node, String data) {
        node.right = new Node(data);
        return node.right;
    }

    /** Pre-order: the node, then everything on its left, then everything on its right. O(n). */
    public String preOrder() {
        StringBuilder out = new StringBuilder();
        preOrder(root, out);
        return out.toString();
    }

    /** In-order: everything on the left, then the node, then everything on its right. O(n). */
    public String inOrder() {
        StringBuilder out = new StringBuilder();
        inOrder(root, out);
        return out.toString();
    }

    /** Post-order: everything on the left, everything on the right, and the node last. O(n). */
    public String postOrder() {
        StringBuilder out = new StringBuilder();
        postOrder(root, out);
        return out.toString();
    }

    /** Level order: row by row from the root down, each row from left to right. O(n) for a full tree, O(n x height) at worst. */
    public String levelOrder() {
        StringBuilder out = new StringBuilder();
        int height = height();
        for (int row = 0; row < height; row++) {
            row(root, row, out);
        }
        return out.toString();
    }

    /** The number of nodes. O(n). */
    public int size() {
        return size(root);
    }

    /** The number of rows: 0 for an empty tree, 1 for a root on its own. O(n). */
    public int height() {
        return height(root);
    }

    /** Search: the node that holds an element, or null. Nothing says which way to go, so O(n). */
    public Node find(String data) {
        return find(root, data);
    }

    private void visit(Node node, StringBuilder out) {
        steps.visit();
        out.append(out.length() > 0 ? ", " : "").append(node.data);
    }

    private void preOrder(Node node, StringBuilder out) {
        steps.enter();
        if (node != null) {                     // base case: an empty part needs no work
            visit(node, out);
            preOrder(node.left, out);
            preOrder(node.right, out);
        }
        steps.exit();
    }

    private void inOrder(Node node, StringBuilder out) {
        steps.enter();
        if (node != null) {
            inOrder(node.left, out);
            visit(node, out);
            inOrder(node.right, out);
        }
        steps.exit();
    }

    private void postOrder(Node node, StringBuilder out) {
        steps.enter();
        if (node != null) {
            postOrder(node.left, out);
            postOrder(node.right, out);
            visit(node, out);
        }
        steps.exit();
    }

    /** Visits the nodes that are {@code down} rows below a node. */
    private void row(Node node, int down, StringBuilder out) {
        steps.enter();
        if (node != null) {
            if (down == 0) {
                visit(node, out);
            } else {
                row(node.left, down - 1, out);
                row(node.right, down - 1, out);
            }
        }
        steps.exit();
    }

    private int size(Node node) {
        steps.enter();
        int size = node == null ? 0 : 1 + size(node.left) + size(node.right);
        steps.exit();
        return size;
    }

    private int height(Node node) {
        steps.enter();
        int height = 0;
        if (node != null) {
            int left = height(node.left);
            int right = height(node.right);
            height = 1 + (left > right ? left : right);
        }
        steps.exit();
        return height;
    }

    private Node find(Node node, String data) {
        steps.enter();
        Node found = null;
        if (node != null) {
            steps.visit();
            found = node.data.equals(data) ? node : find(node.left, data);
            if (found == null) {
                found = find(node.right, data);
            }
        }
        steps.exit();
        return found;
    }
}
