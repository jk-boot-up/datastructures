package com.jk.explore.quadtreerecursive;

/** A square of the map. It holds up to four trees itself, or it is split into four quarters that hold them. */
public final class Square {

    static final int ROOM = 4;

    final int x;
    final int y;
    final int side;
    int count;
    Tree[] trees = new Tree[ROOM];
    Square[] quarters;

    Square(int x, int y, int side) {
        this.x = x;
        this.y = y;
        this.side = side;
    }

    /** The number of trees in the whole square, those in its quarters included. */
    public int count() {
        return count;
    }

    public boolean isSplit() {
        return quarters != null;
    }

    /** One of the trees of a square that is not split. */
    public Tree tree(int i) {
        return trees[i];
    }

    /** One of the quarters: 0 is south-west, 1 south-east, 2 north-west and 3 north-east. */
    public Square quarter(int i) {
        return quarters[i];
    }

    /** The quarter that a place is in. */
    Square quarterAt(int placeX, int placeY) {
        int half = side / 2;
        return quarters[(placeX < x + half ? 0 : 1) + (placeY < y + half ? 0 : 2)];
    }

    void add(Tree tree) {
        trees[count++] = tree;
    }

    /** Makes four quarters, and moves each tree to its own. */
    void split() {
        int half = side / 2;
        quarters = new Square[] {
            new Square(x, y, half), new Square(x + half, y, half),
            new Square(x, y + half, half), new Square(x + half, y + half, half),
        };
        for (Tree tree : trees) {
            quarterAt(tree.x(), tree.y()).add(tree);
        }
        trees = null;
    }
}
