package com.jk.explore.roperecursive;

/**
 * A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.
 *
 * <p>Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of
 * a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.
 *
 * <p>The operations are written recursively: each call does the work at one node and leaves the rest to the next.
 */
public final class RecursiveRope {

    private Node top;                       // null when there is no text
    private final StepCounter steps = new StepCounter();

    public RecursiveRope(String text) {
        insert(0, text);
    }

    public int length() {
        return top == null ? 0 : top.length;
    }

    public int pieces() {
        return top == null ? 0 : top.pieces;
    }

    public StepCounter steps() {
        return steps;
    }

    Node top() {
        return top;
    }

    /** One letter of the text. O(log p) for p pieces. */
    public char charAt(int place) {
        if (place < 0 || place >= length()) {
            throw new IndexOutOfBoundsException("place " + place + " of " + length());
        }
        return charAt(top, place);
    }

    /** Puts a text in before the letter at a place, or at the end. Average O(log p), however long the text is. */
    public void insert(int place, String text) {
        if (place < 0 || place > length()) {
            throw new IndexOutOfBoundsException("place " + place + " of " + length());
        }
        if (text.isEmpty()) {
            return;
        }
        Node piece = new Node(text, 0, text.length());
        top = insert(top, place, piece);
    }

    /** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
    public void delete(int from, int to) {
        if (from < 0 || to < from || to > length()) {
            throw new IndexOutOfBoundsException("places " + from + " to " + to + " of " + length());
        }
        if (top != null) {
            top = delete(top, from, to);
        }
    }

    /** The whole text. O(n) for the letters, and the way through all the pieces. */
    public String text() {
        StringBuilder out = new StringBuilder();
        write(top, out);
        return out.toString();
    }

    private char charAt(Node node, int place) {
        steps.enter();
        char letter;
        if (node.isPiece()) {
            letter = node.source.charAt(node.start + place);
        } else {
            steps.step();
            letter = place < node.left.length ? charAt(node.left, place) : charAt(node.right, place - node.left.length);
        }
        steps.exit();
        return letter;
    }

    /** @return what stands in the place of the node now */
    private Node insert(Node node, int place, Node piece) {
        if (node == null) {
            return piece;
        }
        if (node.isPiece()) {
            if (place == 0) {
                return new Node(piece, node);
            }
            if (place == node.length) {
                return new Node(node, piece);
            }
            Node rest = node.cut(place);
            return new Node(new Node(node, piece), rest);
        }
        steps.step();
        if (place < node.left.length) {
            node.hang(insert(node.left, place, piece), node.right);
        } else {
            node.hang(node.left, insert(node.right, place - node.left.length, piece));
        }
        return settled(node);
    }

    /** The places are counted from the first letter of the node. @return what is left of the node, or null */
    private Node delete(Node node, int from, int to) {
        if (from >= node.length || to <= 0 || from == to) {
            return node;
        }
        if (from <= 0 && to >= node.length) {
            return null;
        }
        if (node.isPiece()) {
            if (from <= 0) {
                return node.cut(to);
            }
            Node rest = to < node.length ? node.cut(to) : null;
            node.length = from;
            return rest == null ? node : new Node(node, rest);
        }
        steps.step();
        int before = node.left.length;
        Node left = delete(node.left, from, to);
        Node right = delete(node.right, from - before, to - before);
        if (left == null || right == null) {
            return left == null ? right : left;
        }
        node.hang(left, right);
        return settled(node);
    }

    private static void write(Node node, StringBuilder out) {
        if (node == null) {
            return;
        }
        if (node.isPiece()) {
            out.append(node.source, node.start, node.start + node.length);
        } else {
            write(node.left, out);
            write(node.right, out);
        }
    }

    /** Hangs the pieces below a joint anew when it leans to one side. */
    private static Node settled(Node node) {
        if (!node.leans()) {
            return node;
        }
        Node[] pieces = new Node[node.pieces];
        Node[] joints = new Node[node.pieces];
        gather(node, pieces, joints, 0);
        return hangInHalves(pieces, joints, 0, pieces.length);
    }

    /** Writes down all pieces from left to right, and the joint behind each of them. @return how many pieces there are so far */
    private static int gather(Node node, Node[] pieces, Node[] joints, int n) {
        if (node.isPiece()) {
            pieces[n] = node;
            return n + 1;
        }
        n = gather(node.left, pieces, joints, n);
        joints[n - 1] = node;
        return gather(node.right, pieces, joints, n);
    }

    private static Node hangInHalves(Node[] pieces, Node[] joints, int from, int to) {
        if (to - from == 1) {
            return pieces[from];
        }
        int middle = (from + to) / 2;
        Node joint = joints[middle - 1];
        joint.hang(hangInHalves(pieces, joints, from, middle), hangInHalves(pieces, joints, middle, to));
        return joint;
    }
}
