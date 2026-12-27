package com.jk.explore.skiplistrecursive;

/** Follows a train line whose express trains skip most stations, and what that does for a search. */
public final class RecursiveSkipListDemo {

    static final String[] STATIONS = {"Ashford", "Bexley", "Carlton", "Denby", "Elstow", "Farley", "Garston",
        "Hailey", "Ickford", "Jarrow", "Kelby", "Lydd", "Marden", "Norley", "Oakley", "Pinner"};
    static final int[] KM = {3, 8, 12, 17, 21, 26, 30, 35, 39, 44, 48, 53, 57, 62, 66, 71};

    private RecursiveSkipListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String station(String name) {
        return name;
    }

    /** The line with a regular pattern: every 2nd station on level 2, every 4th on 3, every 8th on 4; or none. */
    static RecursiveSkipList line(boolean express) {
        RecursiveSkipList line = new RecursiveSkipList(Coin.seeded(2026));
        for (int i = 0; i < STATIONS.length; i++) {
            int height = 1;
            for (int every = 2; express && every <= 8 && (i + 1) % every == 0; every *= 2) {
                height++;
            }
            line.insertWithLevel(KM[i], station(STATIONS[i]), height);
        }
        line.steps().reset();
        return line;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A train that stops everywhere");
        RecursiveSkipList stopping = line(false);
        out.add("  " + stopping.size() + " stations in order of kilometre, in one sorted linked list");
        out.add("  find Marden, km 57: " + stopping.find(57) + " after " + stopping.steps().steps() + " steps, one station at a time");
        out.add("  binary search cannot help: a linked list has no middle to jump to");

        out.heading("Express lines above it");
        RecursiveSkipList line = line(true);
        for (String level : line.describe().split("\n")) {
            out.add("  " + level);
        }
        out.add("  " + line.pointers() + " forward pointers for " + line.size() + " stations, instead of 16");

        out.heading("Ride the express, then change");
        out.add("  find km 57: " + line.find(57) + " after " + line.steps().steps() + " steps" + ", " + line.steps().maxDepth() + " calls deep: each call is one move, forward or down");
        line.steps().reset();
        out.add("  find km 60: " + (line.find(60) == null ? "no station" : "a station") + " after " + line.steps().steps() + " steps, because Norley at km 62 is already too far");

        out.heading("A station opens, and one closes");
        line.steps().reset();
        int height = line.insert(50, station("Quarry"));
        out.add("  insert Quarry at km 50: the coin puts it on " + height + (height == 1 ? " level, " : " levels, ")
                + line.steps().pointerChanges() + " pointers set");
        line.steps().reset();
        line.remove(35);
        out.add("  remove Hailey, which was on 4 levels: " + line.steps().pointerChanges() + " pointers changed, one on each");
        out.add("  nothing is shifted, and no other station changes its levels");
        try {
            line.insert(50, station("Quarry"));
            throw new AssertionError("the same kilometre was taken twice");
        } catch (IllegalArgumentException e) {
            out.add("  insert at km 50 again: " + e.getMessage());
        }

        out.heading("An unlucky coin");
        RecursiveSkipList unlucky = new RecursiveSkipList(Coin.alwaysTails());
        for (int i = STATIONS.length - 1; i >= 0; i--) {
            unlucky.insert(KM[i], station(STATIONS[i]));
        }
        unlucky.steps().reset();
        unlucky.find(57);
        out.add("  every toss is tails, so there is " + unlucky.levels() + " level and no express: " + unlucky.steps().steps() + " steps to Marden again");
        out.add("  the shape depends on the coin and never on the order the stations are added");
        RecursiveSkipList long1 = new RecursiveSkipList(Coin.alwaysTails());
        for (int i = 1_000_000; i > 0; i--) {
            long1.insert(i, "s");
        }
        try {
            long1.find(1_000_000);
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  with 1,000,000 stations and that coin, the recursive search ends in a StackOverflowError");
        }

        out.heading("Good days and bad days");
        int n = 1000;
        RecursiveSkipList big = new RecursiveSkipList(Coin.seeded(2026));
        for (int i = 0; i < n; i++) {
            big.insert(i * 2, "s" + i);
        }
        long[] fair = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.find(i * 2);
            fair[i] = big.steps().steps();
        }
        out.add("  find among 1,000: " + Costs.bestAverageWorst(fair) + " steps, on " + big.levels() + " levels");
        out.add("  one sorted linked list: best 1, average 500.5, worst 1,000 steps");
        out.add("  find, insert and remove: O(log n) on average, O(n) if every toss is tails, which hardly ever happens");
        big.steps().reset();
        for (int i = 0; i < n; i++) {
            big.find(i * 2);
        }
        out.add("  call stack: at most " + big.steps().maxDepth() + " calls deep, one for each move; the loop needs O(1)");
        out.add("  space: " + Costs.number(big.pointers()) + " forward pointers for 1,000 stations, about 2 each: O(n)");
        out.add("  already in Java: java.util.concurrent.ConcurrentSkipListMap");
        return out.text();
    }
}
