package com.jk.explore.intervaltreegenericrecursive;

/** Follows the calendar of one meeting room: is it free, and if not, which meetings clash? */
public final class GenericRecursiveIntervalTreeDemo {

    private GenericRecursiveIntervalTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a node as (left start-end/latest right). */
    static String shape(Node<Integer> node) {
        if (node == null) {
            return "-";
        }
        String text = node.start() + "-" + node.end();
        return node.left() == null && node.right() == null ? text
                : "(" + shape(node.left()) + " " + text + "/" + node.latest() + " " + shape(node.right()) + ")";
    }

    private static String costs(GenericRecursiveIntervalTree<Integer> room, int n) {
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            room.steps().reset();
            room.anyClash(2 * i, 2 * i + 1);
            costs[i] = room.steps().looks();
        }
        return Costs.bestAverageWorst(costs) + " meetings looked at";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Is the room free?");
        out.add("  a calendar holds the meetings of a room, such as 9-10, from nine to ten o'clock");
        out.add("  before a new one goes in, somebody asks which meetings clash with it");
        out.add("  in a list, every meeting has to be looked at, since a long one may have started early");

        out.heading("In order of the start");
        GenericRecursiveIntervalTree<Integer> room = new GenericRecursiveIntervalTree<>();
        room.insert(11, 12);
        room.insert(9, 10);
        room.insert(14, 16);
        room.insert(8, 11);
        room.insert(13, 14);
        room.insert(15, 18);
        out.add("  so keep them in a search tree, with earlier starts to the left and later ones to the right");
        out.add("  and let each node know the latest end in its part, written here after a slash");
        out.add("  " + shape(room.root()));

        out.heading("Whole parts left out");
        room.steps().reset();
        out.add("  12-13: " + (room.anyClash(12, 13) == null ? "free" : "taken") + ", after looking at " + room.steps().looks() + " meetings of " + room.size());
        out.add("  all to the left of 11-12 has ended by 11, so none of it was looked at");
        room.steps().reset();
        Node<Integer> found = room.anyClash(16, 17);
        out.add("  16-17: clashes with " + found.start() + "-" + found.end() + ", found after " + room.steps().looks());
        out.add("  14-16 is no clash: it ends just when the new meeting starts");

        out.heading("Everybody to be asked");
        out.add("  10-14 clashes with " + room.clashes(10, 14));

        out.heading("A meeting called off");
        room.remove(15, 18);
        out.add("  without 15-18, the latest ends above it are earlier: " + shape(room.root()));
        out.add("  now 16-17 is " + (room.anyClash(16, 17) == null ? "free" : "taken"));

        out.heading("Times of our own");
        GenericRecursiveIntervalTree<Time> exact = new GenericRecursiveIntervalTree<>();
        exact.insert(new Time(9, 30), new Time(10, 15));
        exact.insert(new Time(10, 15), new Time(11, 0));
        out.add("  whole hours are not enough, so a record with hours and minutes takes their place");
        out.add("  10:00-10:15 clashes with " + exact.clashes(new Time(10, 0), new Time(10, 15)));
        out.add("  10:00-10:30 clashes with " + exact.clashes(new Time(10, 0), new Time(10, 30)));

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveIntervalTree<Integer> mixed = new GenericRecursiveIntervalTree<>();
        GenericRecursiveIntervalTree<Integer> sorted = new GenericRecursiveIntervalTree<>();
        int[] order = Mixed.order(n);
        for (int i = 0; i < n; i++) {
            mixed.insert(2 * order[i], 2 * order[i] + 1);
            sorted.insert(2 * i, 2 * i + 1);
        }
        out.add("  1,000 meetings booked in a mixed order: " + costs(mixed, n));
        out.add("  1,000 meetings booked from first to last: " + costs(sorted, n));
        out.add("  in that order each one goes to the right of the last, and the tree is a line");
        out.add("  one clash: best O(1), average O(log n), worst O(n); the same for insert and remove");
        out.add("  all clashes: average O(k x log n) for k of them, worst O(n)");
        out.add("  the turns of an AVL tree would keep it low, and make the worst case O(log n)");
        sorted.steps().reset();
        sorted.anyClash(2 * n - 2, 2 * n - 1);
        out.add("  call stack: one call for each row, " + Costs.number(sorted.steps().maxDepth()) + " deep for the line; a much longer line would overflow it");
        out.add("  space: O(n), one node for each meeting");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
