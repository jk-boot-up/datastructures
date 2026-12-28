package com.jk.explore.quadtreerecursive;

/** Follows a visitor in a park who looks for trees on the map of a phone, and zooms in. */
public final class RecursiveQuadtreeDemo {

    private RecursiveQuadtreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a square with its trees as [name name], an empty one as -, and a split one as (four quarters). */
    static String shape(Square square) {
        if (square.count() == 0) {
            return "-";
        }
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < (square.isSplit() ? 4 : square.count()); i++) {
            out.append(i > 0 ? " " : "").append(square.isSplit() ? shape(square.quarter(i)) : square.tree(i).name());
        }
        return square.isSplit() ? "(" + out + ")" : "[" + out + "]";
    }

    /** The number of squares, the split ones included. */
    private static int squares(Square square) {
        int n = 1;
        for (int i = 0; square.isSplit() && i < 4; i++) {
            n += squares(square.quarter(i));
        }
        return n;
    }

    private static int rows(Square square) {
        int most = 0;
        for (int i = 0; square.isSplit() && i < 4; i++) {
            most = Math.max(most, rows(square.quarter(i)));
        }
        return most + 1;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Which trees are on the screen?");
        Tree[] trees = {
            new Tree("Oak", 2, 3), new Tree("Ash", 12, 4), new Tree("Elm", 5, 13), new Tree("Fir", 10, 11), new Tree("Yew", 3, 1),
            new Tree("Lime", 1, 2), new Tree("Pine", 6, 2), new Tree("Birch", 2, 1), new Tree("Maple", 13, 14), new Tree("Beech", 5, 6),
        };
        StringBuilder places = new StringBuilder();
        for (Tree tree : trees) {
            places.append(places.length() > 0 ? ", " : "").append(tree.name()).append(' ').append(tree.x()).append(',').append(tree.y());
        }
        out.add("  the map of a park is 16 wide and 16 high, and has ten trees: " + places);
        out.add("  the screen of a phone shows a part of the map, and has to find the trees on that part");
        out.add("  a list would have to look at every tree each time the map moves, and a big park has thousands");

        out.heading("One square, until it is full");
        RecursiveQuadtree park = new RecursiveQuadtree(16);
        for (int i = 0; i < 4; i++) {
            park.insert(trees[i]);
        }
        out.add("  a square has room for four trees, so at first the whole park is one square: " + shape(park.root()));
        park.insert(trees[4]);
        out.add("  Yew is the fifth, so the square is split into four quarters, and each tree moves to its own");
        out.add("  as (south-west south-east north-west north-east): " + shape(park.root()));

        out.heading("Small squares only where it is crowded");
        for (int i = 5; i < trees.length; i++) {
            park.insert(trees[i]);
        }
        out.add("  with all ten trees: " + shape(park.root()));
        out.add("  only the south-west was too full, so only the south-west was split again");

        out.heading("Zooming in");
        Square root = park.root();
        out.add("  zoomed out, there is one number for each quarter: " + root.quarter(0).count() + ", " + root.quarter(1).count()
                + ", " + root.quarter(2).count() + ", " + root.quarter(3).count());
        out.add("  each square knows how many trees it has, so no tree had to be looked at");
        Area screen = new Area(4, 11, 0, 7);
        park.steps().reset();
        String names = park.inside(screen);
        out.add("  zoomed in on x from 4 to 11 and y from 0 to 7: " + names + ", after opening " + park.steps().opens() + " squares of " + squares(root));
        out.add("  the crowded corner is not on the screen, so its four trees were never looked at");

        out.heading("Two trees are cut down");
        park.remove(6, 2);
        park.remove(1, 2);
        out.add("  without Pine and Lime the south-west has four trees left, and they fit in one square again");
        out.add("  now: " + shape(root));

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveQuadtree wood = new RecursiveQuadtree(1024);
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            wood.insert(new Tree("tree", order[i], i));
        }
        long[] atCosts = new long[n];
        long[] insideCosts = new long[n];
        long[] countCosts = new long[n];
        for (int i = 0; i < n; i++) {
            wood.steps().reset();
            wood.at(order[i], i);
            atCosts[i] = wood.steps().opens();
            int x = i * 617 % 925;
            int y = i * 389 % 925;
            Area part = new Area(x, x + 99, y, y + 99);
            wood.steps().reset();
            wood.inside(part);
            insideCosts[i] = wood.steps().opens();
            wood.steps().reset();
            wood.count(part);
            countCosts[i] = wood.steps().opens();
        }
        out.add("  1,000 trees all over a map of 1,024 by 1,024 make " + Costs.number(squares(wood.root())) + " squares in " + rows(wood.root()) + " rows");
        out.add("  finding one of them by its place: " + Costs.bestAverageWorst(atCosts) + " squares opened");
        out.add("  all trees on a screen of 100 by 100: " + Costs.bestAverageWorst(insideCosts));
        out.add("  only the number of trees on it: " + Costs.bestAverageWorst(countCosts));
        RecursiveQuadtree huge = new RecursiveQuadtree(1 << 20);
        for (int i = 0; i < 5; i++) {
            huge.insert(new Tree("tree", i, 0));
        }
        huge.steps().reset();
        huge.at(0, 0);
        out.add("  five trees side by side on a map of 1,048,576 by 1,048,576: " + huge.steps().opens() + " squares opened to find one of them");
        out.add("  they stay together in the same quarter, so the squares are halved again and again");
        out.add("  find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s");
        out.add("  trees on a screen: best O(1), average the few squares that the screen touches, worst all squares");
        out.add("  call stack: one call for each row, " + rows(huge.root()) + " deep here, and never more than 30");
        out.add("  space: average O(n), worst O(n log s), when crowded places need many rows of squares");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
