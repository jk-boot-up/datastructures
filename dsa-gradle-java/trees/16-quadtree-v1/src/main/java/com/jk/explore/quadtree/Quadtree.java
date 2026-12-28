package com.jk.explore.quadtree;

/**
 * A quadtree: a map cut into squares, with small squares only where there is much to see. Quad means four.
 *
 * <p>The whole map is one square with room for four trees. When a fifth one comes, the square is split into
 * four quarters, and each tree moves to its own quarter. A quarter that gets too full is split in the same way.
 * When there are only four trees left in a split square, they move back together.
 *
 * <p>To find the trees on a part of the map, leave out every square that does not touch that part.
 *
 * <p>The side of the map is a power of two, so that it can be halved again and again. One place holds one tree,
 * so a square of 2 by 2 is never too full, and that is where the splitting ends.
 *
 * <p>Written with loops. The squares left for later wait in an array.
 */
public final class Quadtree {

    /** The largest map has a side of 2 to the power of 30, and the smallest square that is ever used one of 2. */
    private static final int MOST_ROWS = 30;
    /** Opening a square takes one away from those that wait and adds four, so three more for each row. */
    private static final int MOST_WAITING = 3 * MOST_ROWS + 1;

    private final Square root;
    private final StepCounter steps = new StepCounter();

    /** @param side the width and the height of the map, a power of two */
    public Quadtree(int side) {
        if (side < 1 || side > 1 << MOST_ROWS || Integer.bitCount(side) != 1) {
            throw new IllegalArgumentException("the side of the map must be a power of two, not " + side);
        }
        root = new Square(0, 0, side);
    }

    public Square root() {
        return root;
    }

    public int size() {
        return root.count;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The tree at a place, or null. Average O(log n), worst O(log s) for a map with a side of s. */
    public Tree at(int x, int y) {
        Square square = root;
        steps.open();
        while (square.quarters != null) {
            square = square.quarterAt(x, y);
            steps.open();
        }
        for (int i = 0; i < square.count; i++) {
            if (square.trees[i].x() == x && square.trees[i].y() == y) {
                return square.trees[i];
            }
        }
        return null;
    }

    /** Adds a tree. Average O(log n), worst O(log s). @return false if there is one in the same place */
    public boolean insert(Tree tree) {
        if (tree.x() < 0 || tree.x() >= root.side || tree.y() < 0 || tree.y() >= root.side) {
            throw new IllegalArgumentException(tree.x() + "," + tree.y() + " is not on the map");
        }
        if (at(tree.x(), tree.y()) != null) {
            return false;
        }
        Square square = root;
        while (square.quarters != null || square.count == Square.ROOM) {
            if (square.quarters == null) {
                square.split();
            }
            square.count++;
            square = square.quarterAt(tree.x(), tree.y());
        }
        square.add(tree);
        return true;
    }

    /** Takes the tree at a place away. Average O(log n), worst O(log s). @return false if there is none */
    public boolean remove(int x, int y) {
        Tree gone = at(x, y);
        if (gone == null) {
            return false;
        }
        Square square = root;
        Square roomy = null;                    // the largest square that has few enough trees now
        while (square.quarters != null) {
            square.count--;
            if (roomy == null && square.count <= Square.ROOM) {
                roomy = square;
            }
            square = square.quarterAt(x, y);
        }
        takeOut(square, gone);
        if (roomy != null) {
            gather(roomy);
        }
        return true;
    }

    /** Moves the trees of all quarters back into the square itself. */
    private static void gather(Square square) {
        Square[] waiting = new Square[MOST_WAITING];
        int n = push(square, waiting, 0);
        square.quarters = null;
        square.trees = new Tree[Square.ROOM];
        square.count = 0;
        while (n > 0) {
            Square part = waiting[--n];
            if (part.quarters != null) {
                n = push(part, waiting, n);
                continue;
            }
            for (int i = 0; i < part.count; i++) {
                square.add(part.trees[i]);
            }
        }
    }

    /** Lets the quarters of a square wait, the first one on top. @return how many are waiting now */
    private static int push(Square square, Square[] waiting, int n) {
        int now = n;
        for (int i = 3; i >= 0; i--) {
            waiting[now++] = square.quarters[i];
        }
        return now;
    }

    /** Puts the last tree of the square in the place of the one that goes. */
    private static void takeOut(Square square, Tree gone) {
        int i = 0;
        while (square.trees[i] != gone) {
            i++;
        }
        square.trees[i] = square.trees[--square.count];
        square.trees[square.count] = null;
    }

    /** The names of the trees in an area, separated by commas. It opens only squares that touch the area. */
    public String inside(Area area) {
        StringBuilder out = new StringBuilder();
        Square[] waiting = new Square[MOST_WAITING];
        int n = 0;
        waiting[n++] = root;
        while (n > 0) {
            Square square = waiting[--n];
            if (area.misses(square)) {
                continue;
            }
            steps.open();
            if (square.quarters != null) {
                n = push(square, waiting, n);
                continue;
            }
            for (int i = 0; i < square.count; i++) {
                if (area.has(square.trees[i])) {
                    out.append(out.length() > 0 ? ", " : "").append(square.trees[i].name());
                }
            }
        }
        return out.toString();
    }

    /** How many trees are in an area. A square that is wholly in the area knows its number, and stays closed. */
    public int count(Area area) {
        int found = 0;
        Square[] waiting = new Square[MOST_WAITING];
        int n = 0;
        waiting[n++] = root;
        while (n > 0) {
            Square square = waiting[--n];
            if (area.misses(square)) {
                continue;
            }
            if (area.covers(square)) {
                found += square.count;
                continue;
            }
            steps.open();
            if (square.quarters != null) {
                n = push(square, waiting, n);
                continue;
            }
            for (int i = 0; i < square.count; i++) {
                found += area.has(square.trees[i]) ? 1 : 0;
            }
        }
        return found;
    }
}
