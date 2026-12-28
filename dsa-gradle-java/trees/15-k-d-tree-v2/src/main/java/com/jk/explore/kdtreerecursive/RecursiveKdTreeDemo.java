package com.jk.explore.kdtreerecursive;

/** Follows somebody in a town who wants to know the nearest bus stop. */
public final class RecursiveKdTreeDemo {

    private RecursiveKdTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a node as (left name right). */
    static String shape(Node node) {
        if (node == null) {
            return "-";
        }
        return node.left() == null && node.right() == null ? node.stop().name()
                : "(" + shape(node.left()) + " " + node.stop().name() + " " + shape(node.right()) + ")";
    }

    private static long looks(RecursiveKdTree stops, int x, int y) {
        stops.steps().reset();
        stops.nearest(x, y);
        return stops.steps().looks();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Which bus stop is nearest?");
        Stop[] town = {
            new Stop("Harbour", 2, 3), new Stop("School", 4, 7), new Stop("Library", 5, 4),
            new Stop("Station", 7, 2), new Stop("Market", 8, 1), new Stop("Park", 9, 6),
        };
        StringBuilder places = new StringBuilder();
        for (Stop stop : town) {
            places.append(places.length() > 0 ? ", " : "").append(stop.name()).append(' ').append(stop.x()).append(',').append(stop.y());
        }
        out.add("  a town has six stops, each with an x and a y on the map: " + places);
        out.add("  a list would have to measure the way to every stop, and a big city has thousands");
        out.add("  sorting them by x alone is no help: a stop with nearly the same x can be far away in y");

        out.heading("Cut the map in two, again and again");
        RecursiveKdTree stops = new RecursiveKdTree();
        stops.insertBalanced(town);
        out.add("  Station has the middle x, so a line through it cuts the map into left and right");
        out.add("  the left part is cut by y through Library, the right part by y through Park");
        out.add("  as (left stop right): " + shape(stops.root()));

        out.heading("Standing at 9,2");
        long looks = looks(stops, 9, 2);
        out.add("  nearest: " + stops.nearest(9, 2).name() + ", after looking at " + looks + " stops of " + stops.size());
        out.add("  Station's line is 2 away and Market is nearer, so nothing to the left of the line can win");

        out.heading("Standing at 2,5");
        looks = looks(stops, 2, 5);
        out.add("  nearest: " + stops.nearest(2, 5).name() + ", after looking at " + looks);
        out.add("  on this side of Library's line the best is School, but the line is only 1 away");
        out.add("  so the other side is looked at too, and Harbour is there");

        out.heading("Stops on a part of the map");
        out.add("  x from 4 to 8 and y from 1 to 4: " + stops.inside(4, 8, 1, 4));

        out.heading("Good days and bad days");
        int n = 1000;
        Stop[] city = new Stop[n];
        Stop[] road = new Stop[n];
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            city[i] = new Stop("stop", order[i], i);
            road[i] = new Stop("stop", i, i);
        }
        RecursiveKdTree low = new RecursiveKdTree();
        low.insertBalanced(city);
        RecursiveKdTree line = new RecursiveKdTree();
        for (Stop stop : road) {
            line.insert(stop);
        }
        long[] lowCosts = new long[n];
        long[] lineCosts = new long[n];
        for (int i = 0; i < n; i++) {
            lowCosts[i] = looks(low, i * 617 % n, i * 389 % n);
            lineCosts[i] = looks(line, i, i);
        }
        out.add("  1,000 stops all over a city, the middle one first, in " + low.rows() + " rows: " + Costs.bestAverageWorst(lowCosts) + " stops looked at");
        out.add("  1,000 stops on one straight road, added from end to end, in " + Costs.number(line.rows()) + " rows: " + Costs.bestAverageWorst(lineCosts));
        RecursiveKdTree circle = new RecursiveKdTree();
        int radius = 65;
        for (int x = -radius; x <= radius; x++) {
            for (int y = -radius; y <= radius; y++) {
                if (x * x + y * y == radius * radius) {
                    circle.insert(new Stop("stop", x, y));
                }
            }
        }
        out.add("  " + circle.size() + " stops in a circle, and you in the middle: " + looks(circle, 0, 0) + " looked at, since all are equally far");
        out.add("  nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)");
        out.add("  insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)");
        line.steps().reset();
        line.nearest(n, n);
        out.add("  call stack: one call for each row, " + low.rows() + " deep in the city and " + Costs.number(line.steps().maxDepth()) + " on the road");
        out.add("  space: O(n), one node for each stop");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
