package com.jk.explore.quadtreerecursive;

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
 * <p>Written recursively, one call for each row of squares.
 */
public final class RecursiveQuadtree {

    /** The largest map has a side of 2 to the power of 30, and the smallest square that is ever used one of 2. */
    private static final int MOST_ROWS = 30;

    private final Square root;
    private final StepCounter steps = new StepCounter();

    /** @param side the width and the height of the map, a power of two */
    public RecursiveQuadtree(int side) {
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
        return at(root, x, y);
    }

    private Tree at(Square square, int x, int y) {
        steps.enter();
        steps.open();
        Tree found = null;
        if (square.quarters != null) {
            found = at(square.quarterAt(x, y), x, y);
        } else {                                // base case: a square that is not split
            for (int i = 0; i < square.count; i++) {
                if (square.trees[i].x() == x && square.trees[i].y() == y) {
                    found = square.trees[i];
                }
            }
        }
        steps.exit();
        return found;
    }

    /** Adds a tree. Average O(log n), worst O(log s). @return false if there is one in the same place */
    public boolean insert(Tree tree) {
        if (tree.x() < 0 || tree.x() >= root.side || tree.y() < 0 || tree.y() >= root.side) {
            throw new IllegalArgumentException(tree.x() + "," + tree.y() + " is not on the map");
        }
        if (at(tree.x(), tree.y()) != null) {
            return false;
        }
        insert(root, tree);
        return true;
    }

    private void insert(Square square, Tree tree) {
        if (square.quarters == null && square.count < Square.ROOM) {    // base case: there is room
            square.add(tree);
            return;
        }
        if (square.quarters == null) {
            square.split();
        }
        square.count++;
        insert(square.quarterAt(tree.x(), tree.y()), tree);
    }

    /** Takes the tree at a place away. Average O(log n), worst O(log s). @return false if there is none */
    public boolean remove(int x, int y) {
        Tree gone = at(x, y);
        if (gone == null) {
            return false;
        }
        remove(root, gone);
        return true;
    }

    private void remove(Square square, Tree gone) {
        if (square.quarters == null) {          // base case: the square that holds the tree
            takeOut(square, gone);
            return;
        }
        remove(square.quarterAt(gone.x(), gone.y()), gone);
        square.count--;
        if (square.count <= Square.ROOM) {      // few enough for one square again
            Square[] quarters = square.quarters;
            square.quarters = null;
            square.trees = new Tree[Square.ROOM];
            square.count = 0;
            for (Square quarter : quarters) {   // the quarters did the same before, so none of them is split
                for (int i = 0; i < quarter.count; i++) {
                    square.add(quarter.trees[i]);
                }
            }
        }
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
        inside(root, area, out);
        return out.toString();
    }

    private void inside(Square square, Area area, StringBuilder out) {
        if (area.misses(square)) {
            return;
        }
        steps.enter();
        steps.open();
        if (square.quarters != null) {
            for (Square quarter : square.quarters) {
                inside(quarter, area, out);
            }
        } else {
            for (int i = 0; i < square.count; i++) {
                if (area.has(square.trees[i])) {
                    out.append(out.length() > 0 ? ", " : "").append(square.trees[i].name());
                }
            }
        }
        steps.exit();
    }

    /** How many trees are in an area. A square that is wholly in the area knows its number, and stays closed. */
    public int count(Area area) {
        return count(root, area);
    }

    private int count(Square square, Area area) {
        if (area.misses(square)) {
            return 0;
        }
        if (area.covers(square)) {
            return square.count;
        }
        steps.enter();
        steps.open();
        int found = 0;
        if (square.quarters != null) {
            for (Square quarter : square.quarters) {
                found += count(quarter, area);
            }
        } else {
            for (int i = 0; i < square.count; i++) {
                found += area.has(square.trees[i]) ? 1 : 0;
            }
        }
        steps.exit();
        return found;
    }
}
