package com.jk.explore.indexedpriorityqueuegeneric;

/** Follows the board of an airport, where the next flight to leave is on top and every delay changes the order. */
public final class GenericIndexedPriorityQueueDemo {

    private static final String[] CITIES = {"Oslo", "Rome", "Cairo", "Lima", "Paris", "Delhi"};
    private static final int OSLO = 0;
    private static final int ROME = 1;
    private static final int CAIRO = 2;

    private GenericIndexedPriorityQueueDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** 905 is five past nine. */
    private static String flight(GenericIndexedPriorityQueue<Integer> board, int item) {
        int time = board.priorityOf(item);
        return CITIES[item] + " " + time / 100 + ":" + time % 100 / 10 + time % 10;
    }

    /** The rows of the heap, with a stroke between two rows. */
    private static String rows(GenericIndexedPriorityQueue<Integer> board) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < board.size(); i++) {
            boolean newRow = (i & (i + 1)) == 0;        // places 1, 3, 7, 15 ... begin a row
            out.append(i == 0 ? "" : newRow ? " / " : ", ").append(flight(board, board.itemAt(i)));
        }
        return out.toString();
    }

    private static String places(GenericIndexedPriorityQueue<Integer> board) {
        StringBuilder out = new StringBuilder();
        for (int item = 0; item < CITIES.length; item++) {
            out.append(item == 0 ? "" : ", ").append(CITIES[item]).append(" ").append(board.placeOf(item));
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A board that keeps changing");
        out.add("  an airport wants to know which flight leaves next, and a heap has that one always at the front");
        out.add("  but then a flight is delayed, and a heap cannot say where that flight is");
        out.add("  among 1,000 flights, looking for it takes 500.5 looks on average");

        out.heading("Every flight knows its place");
        GenericIndexedPriorityQueue<Integer> board = new GenericIndexedPriorityQueue<>(CITIES.length);
        int[] times = {930, 905, 950, 910, 940, 920};
        for (int item = 0; item < times.length; item++) {
            board.insert(item, times[item]);
        }
        out.add("  the heap, row by row: " + rows(board));
        out.add("  a second array has the place of each flight: " + places(board));
        out.add("  whenever a flight moves in the heap, its place is written down again");

        out.heading("A flight is delayed");
        board.steps().reset();
        int before = board.placeOf(ROME);
        board.change(ROME, 945);
        out.add("  Rome is now at 9:45; it is found at place " + before + " in one step, and sinks: " + board.steps().moves() + " moves");
        out.add("  " + rows(board));

        out.heading("A flight is brought forward");
        board.steps().reset();
        before = board.placeOf(CAIRO);
        board.change(CAIRO, 900);
        out.add("  Cairo is now at 9:00; it is found at place " + before + ", and climbs: " + board.steps().moves() + " moves");
        out.add("  " + rows(board));

        out.heading("A flight is cancelled");
        before = board.placeOf(OSLO);
        board.remove(OSLO);
        out.add("  Oslo is taken out of place " + before + ", and the last flight in the heap, Delhi, goes there");
        out.add("  it would climb or sink from there, but here it is right already: " + rows(board));

        out.heading("One after another they leave");
        StringBuilder left = new StringBuilder();
        while (board.size() > 0) {
            left.append(left.length() > 0 ? ", " : "").append(flight(board, board.first()));
            board.removeFirst();
        }
        out.add("  " + left);
        try {
            board.removeFirst();
        } catch (IllegalStateException e) {
            out.add("  and once more: " + e.getMessage());
        }

        out.heading("Any priority with an order");
        GenericIndexedPriorityQueue<Departure> week = new GenericIndexedPriorityQueue<>(CITIES.length);
        week.insert(OSLO, new Departure(2, 8));
        week.insert(ROME, new Departure(1, 17));
        week.insert(CAIRO, new Departure(1, 6));
        week.change(CAIRO, new Departure(3, 6));
        out.add("  GenericIndexedPriorityQueue<Departure>: Cairo was first, and is moved to " + week.priorityOf(CAIRO));
        out.add("  now the first is " + CITIES[week.first()] + ", on " + week.priorityOf(week.first()));

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        GenericIndexedPriorityQueue<Integer> big = new GenericIndexedPriorityQueue<>(n);
        for (int item = 0; item < n; item++) {
            big.insert(item, order[item]);
        }
        long[] costs = new long[n];
        for (int item = 0; item < n; item++) {
            big.steps().reset();
            big.change(item, order[n - 1 - item]);
            costs[item] = big.steps().moves();
        }
        out.add("  1,000 flights, and each gets a new time: " + Costs.bestAverageWorst(costs) + " moves");
        out.add("  first, contains and placeOf: O(1); insert: O(1) on average, O(log n) at worst");
        out.add("  change, remove and removeFirst: O(log n) at worst");
        out.add("  in a plain heap, a change is O(n), because the flight has to be looked for");
        out.add("  space: O(n), three arrays with one place for each flight");
        out.add("  a satnav looks for the shortest way like this: a better way to a town changes its place in the queue");
        out.add("  already in Java: nothing; java.util.PriorityQueue has to search before it can remove");
        return out.text();
    }
}
