package com.jk.explore.rope;

/**
 * A long text in many pieces, joined by a tree. An edit changes a few nodes and never moves a letter.
 *
 * <p>Each joint knows how many letters are below it, and that shows the way to any place in the text. When one side of
 * a joint gets far too many pieces, the pieces below it are hung anew, in halves, so all ways stay short.
 */
public final class Rope {

    private Node top;                       // null when there is no text
    private final StepCounter steps = new StepCounter();

    public Rope(String text) {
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
        Node piece = find(place);
        return piece.source.charAt(piece.start + place - lettersBefore(piece));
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
        if (top == null) {
            top = piece;
            return;
        }
        Node old = find(place);
        Node above = old.above;
        int inside = place - lettersBefore(old);
        Node joint;
        if (inside == 0) {
            joint = new Node(piece, old);
        } else if (inside == old.length) {
            joint = new Node(old, piece);
        } else {
            Node rest = old.cut(inside);
            joint = new Node(new Node(old, piece), rest);
        }
        replace(above, old, joint);
        settle(above);
    }

    /** Takes out the letters from one place up to, but not including, another. O(log p) for each piece that is touched. */
    public void delete(int from, int to) {
        if (from < 0 || to < from || to > length()) {
            throw new IndexOutOfBoundsException("places " + from + " to " + to + " of " + length());
        }
        while (from < to) {                                     // one piece after another
            Node piece = find(from);
            Node above = piece.above;
            int inside = from - lettersBefore(piece);
            int gone = Math.min(to - from, piece.length - inside);
            if (gone == piece.length) {
                remove(piece);
            } else if (inside > 0 && inside + gone < piece.length) {
                Node rest = piece.cut(inside + gone);           // from the middle: a piece on each side is left
                piece.length = inside;
                replace(above, piece, new Node(piece, rest));
                settle(above);
            } else {
                piece.start += inside == 0 ? gone : 0;          // from an end: the window gets smaller
                piece.length -= gone;
                settle(above);
            }
            to -= gone;
        }
    }

    /** The whole text. O(n) for the letters, and the way through all the pieces. */
    public String text() {
        StringBuilder out = new StringBuilder();
        while (out.length() < length()) {
            Node piece = find(out.length());
            out.append(piece.source, piece.start, piece.start + piece.length);
        }
        return out.toString();
    }

    /** The piece with the letter at a place; the end of the text belongs to the last piece. */
    private Node find(int place) {
        Node node = top;
        while (!node.isPiece()) {
            steps.step();
            if (place < node.left.length) {
                node = node.left;
            } else {
                place -= node.left.length;
                node = node.right;
            }
        }
        return node;
    }

    /** How many letters of the text come before a piece: on the way up, all that hangs to the left. */
    private static int lettersBefore(Node piece) {
        int letters = 0;
        for (Node node = piece; node.above != null; node = node.above) {
            if (node == node.above.right) {
                letters += node.above.left.length;
            }
        }
        return letters;
    }

    private void replace(Node above, Node old, Node node) {
        node.above = above;
        if (above == null) {
            top = node;
        } else if (above.left == old) {
            above.left = node;
        } else {
            above.right = node;
        }
    }

    /** Takes a whole piece out. The joint above it is not needed any more, and its other side takes its place. */
    private void remove(Node piece) {
        Node joint = piece.above;
        if (joint == null) {
            top = null;
            return;
        }
        Node above = joint.above;
        replace(above, joint, joint.left == piece ? joint.right : joint.left);
        settle(above);
    }

    /** Adds up anew on the way to the top, and hangs the pieces anew below the highest joint that leans to one side. */
    private void settle(Node node) {
        Node leaning = null;
        for (; node != null; node = node.above) {
            node.hang(node.left, node.right);
            if (node.leans()) {
                leaning = node;
            }
        }
        if (leaning != null) {
            hangAnew(leaning);
        }
    }

    private static void hangAnew(Node node) {
        int n = node.pieces;
        Node[] pieces = new Node[n];
        Node[] joints = new Node[n];
        Node[] waiting = new Node[n];
        int found = 0;
        int joined = 0;
        int count = 0;
        waiting[count++] = node;
        while (count > 0) {                                     // write down all pieces from left to right
            Node next = waiting[--count];
            if (next.isPiece()) {
                pieces[found++] = next;
            } else {
                joints[joined++] = next;
                waiting[count++] = next.right;
                waiting[count++] = next.left;
            }
        }
        int[] first = new int[n];                               // each joint gets a row of pieces, and shares it out in halves
        int used = 1;
        for (int i = 0; i < used; i++) {
            int half = joints[i].pieces / 2;
            int rest = joints[i].pieces - half;
            int middle = first[i] + half;
            joints[i].left = half == 1 ? pieces[first[i]] : joints[used];
            if (half > 1) {
                first[used] = first[i];
                joints[used++].pieces = half;
            }
            joints[i].right = rest == 1 ? pieces[middle] : joints[used];
            if (rest > 1) {
                first[used] = middle;
                joints[used++].pieces = rest;
            }
        }
        for (int i = used - 1; i >= 0; i--) {                   // from the bottom to the top
            joints[i].hang(joints[i].left, joints[i].right);
        }
    }
}
