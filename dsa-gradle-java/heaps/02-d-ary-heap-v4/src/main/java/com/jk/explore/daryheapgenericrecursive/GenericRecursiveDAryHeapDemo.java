package com.jk.explore.daryheapgenericrecursive;

/** Follows a big emergency department, where a heap with more ways down has fewer rows to climb. */
public final class GenericRecursiveDAryHeapDemo {

    private GenericRecursiveDAryHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** One line of the comparison: what it costs to put in 1,000 patients, and to call them all in. */
    private static String line(int ways, int[] order) {
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(ways);
        for (int urgency : order) {
            heap.insert(urgency);
        }
        long in = heap.steps().compares();
        heap.steps().reset();
        while (heap.size() > 0) {
            heap.removeFirst();
        }
        long out = heap.steps().compares();
        return String.format("  %d ways down: %d rows, %,d comparisons to put all in, %,d to call all in", ways, rows(ways, order.length), in, out);
    }

    private static int rows(int ways, int n) {
        int rows = 0;
        for (long full = 0, row = 1; full < n; row *= ways) {
            full += row;
            rows++;
        }
        return rows;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A long way up");
        out.add("  in a binary heap two patients are below each one, so a million patients make " + rows(2, 1_000_000) + " rows");
        out.add("  somebody very urgent, who comes in at the end, has to climb them all");

        out.heading("Four below each, instead of two");
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(4);
        for (int urgency : new int[] {5, 3, 8, 6, 4, 7, 9, 2, 6}) {
            heap.insert(urgency);
        }
        out.add("  nobody is more urgent than the one above, as before, but now four are below each");
        out.add("  5, 3, 8, 6, 4, 7, 9, 2, 6 have arrived, row by row: " + heap);
        out.add("  a million patients make " + rows(4, 1_000_000) + " rows");
        out.add("  above place i is place (i - 1) / 4, and below it are places 4i + 1 to 4i + 4");

        out.heading("Somebody very urgent");
        heap.steps().reset();
        heap.insert(1);
        out.add("  a 1 comes in at the end and climbs: " + heap.steps().moves() + " moves, " + heap.steps().compares() + " comparisons");
        out.add("  " + heap);
        out.add("  only the one above is asked, so more ways down make climbing cheaper");

        out.heading("The first is called in");
        heap.steps().reset();
        out.add("  " + heap.removeFirst() + " leaves, and the last one takes the empty place and sinks");
        out.add("  in each row, the most urgent of the four below has to be found first: " + heap.steps().moves() + " move, "
                + heap.steps().compares() + " comparisons");
        out.add("  " + heap);

        out.heading("How many ways are best?");
        int[] order = Mixed.order(1000);
        out.add("  1,000 patients in a mixed order:");
        for (int ways : new int[] {2, 3, 4, 8, 16}) {
            out.add(line(ways, order));
        }
        out.add("  many more come in than are called: take more ways; as many: three or four are a good choice");

        out.heading("Any element with an order");
        GenericRecursiveDAryHeap<Patient> patients = new GenericRecursiveDAryHeap<>(4);
        patients.insert(new Patient("Ann", 6));
        patients.insert(new Patient("Ben", 2));
        patients.insert(new Patient("Cat", 4));
        out.add("  GenericRecursiveDAryHeap<Patient>, ordered by urgency: " + patients.removeFirst() + ", then " + patients.removeFirst()
                + ", then " + patients.removeFirst());

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveDAryHeap<Integer> four = new GenericRecursiveDAryHeap<>(4);
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            four.steps().reset();
            four.insert(order[i]);
            costs[i] = four.steps().moves();
        }
        out.add("  four ways, 1,000 patients in a mixed order, each put in: " + Costs.bestAverageWorst(costs) + " moves");
        for (int i = 0; i < n; i++) {
            four.steps().reset();
            four.removeFirst();
            costs[i] = four.steps().moves();
        }
        out.add("  and each called in: " + Costs.bestAverageWorst(costs) + " moves");
        out.add("  first: O(1); insert, with d ways: O(1) on average, O(log n / log d) at worst");
        out.add("  removeFirst: O(d x log n / log d), since d patients are compared in each row");
        out.add("  call stack: one call for each row, " + rows(4, n) + " deep at most for 1,000 patients");
        out.add("  space: O(n), one array and no pointers");
        out.add("  the four below a place lie side by side in memory, which a real computer reads quickly");
        out.add("  already in Java: nothing; java.util.PriorityQueue always has two ways down");
        return out.text();
    }
}
