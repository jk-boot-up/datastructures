package com.jk.explore.binaryheapgenericrecursive;

/** Follows a hospital's emergency department, where the most urgent patient is always seen first. */
public final class GenericRecursiveBinaryHeapDemo {

    private GenericRecursiveBinaryHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveBinaryHeap<Integer> of(int... urgencies) {
        GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>();
        for (int urgency : urgencies) {
            heap.insert(urgency);
        }
        return heap;
    }

    private static String memory(GenericRecursiveBinaryHeap<Integer> heap) {
        StringBuilder out = new StringBuilder("[");
        for (int i = 0; i < heap.size(); i++) {
            out.append(i > 0 ? ", " : "").append(heap.at(i));
        }
        return out.append("]").toString();
    }

    private static String takeAll(GenericRecursiveBinaryHeap<Integer> heap) {
        StringBuilder out = new StringBuilder();
        while (heap.size() > 0) {
            out.append(out.length() > 0 ? ", " : "").append(heap.removeFirst());
        }
        return out.toString();
    }

    /** What putting n patients in costs, one by one. */
    private static long[] inserts(GenericRecursiveBinaryHeap<Integer> heap, int[] order) {
        long[] costs = new long[order.length];
        for (int i = 0; i < order.length; i++) {
            heap.steps().reset();
            heap.insert(order[i]);
            costs[i] = heap.steps().moves();
        }
        return costs;
    }

    private static long sum(long[] costs) {
        long sum = 0;
        for (long cost : costs) {
            sum += cost;
        }
        return sum;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Who is seen next?");
        out.add("  in an emergency department, every patient gets a number: 1 is the most urgent, 9 can wait");
        out.add("  in order of arrival, somebody with a 1 might sit behind ten with a 9");
        out.add("  in a list kept in order, every new patient pushes others along, and in a big one that is slow");

        out.heading("Only the front has to be right");
        GenericRecursiveBinaryHeap<Integer> heap = of(5, 3, 8, 6, 4, 7);
        out.add("  nobody asks who is fifth; only who is first has to be known, so a little order is enough");
        out.add("  the rule: nobody is more urgent than the one just above");
        out.add("  5, 3, 8, 6, 4, 7 have arrived, row by row: " + heap);

        out.heading("A tree without pointers");
        out.add("  every row is full before the next begins, so the rows fit in an array without gaps: " + memory(heap));
        out.add("  above place i is place (i - 1) / 2, and below it are places 2i + 1 and 2i + 2");
        out.add("  the " + heap.at(4) + " is at place 4, so above it is place 1, the " + heap.at(1));

        out.heading("Somebody very urgent");
        heap.steps().reset();
        heap.insert(1);
        out.add("  a 1 comes in at the end, below the 7, and climbs while it is more urgent than the one above");
        out.add("  after " + heap.steps().moves() + " moves it is at the front: " + heap);

        out.heading("The first is called in");
        heap.steps().reset();
        out.add("  " + heap.removeFirst() + " leaves, and the last one, 7, takes the empty place at the front");
        out.add("  there it sinks, always changing places with the more urgent of the two below: " + heap.steps().moves() + " move");
        out.add("  " + heap);
        out.add("  called in one after another: " + takeAll(heap));
        try {
            heap.removeFirst();
        } catch (IllegalStateException e) {
            out.add("  and once more: " + e.getMessage());
        }

        out.heading("A whole bus at once");
        Integer[] bus = {9, 5, 7, 2, 6, 1, 4};
        out.add("  seven people from one accident, as they come: 9 / 5 7 / 2 6 1 4");
        out.add("  the lowest row is left as it is, and everybody above it sinks to the right place, from the last to the first");
        out.add("  " + new GenericRecursiveBinaryHeap<>(bus));

        out.heading("Any element with an order");
        GenericRecursiveBinaryHeap<Patient> patients = new GenericRecursiveBinaryHeap<>();
        patients.insert(new Patient("Ann", 6));
        patients.insert(new Patient("Ben", 2));
        patients.insert(new Patient("Cat", 4));
        out.add("  GenericRecursiveBinaryHeap<Patient>, ordered by urgency: " + patients.removeFirst() + ", then " + patients.removeFirst()
                + ", then " + patients.removeFirst());

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        GenericRecursiveBinaryHeap<Integer> mixed = new GenericRecursiveBinaryHeap<>();
        out.add("  1,000 patients in a mixed order, each put in: " + Costs.bestAverageWorst(inserts(mixed, order)) + " moves");
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            mixed.steps().reset();
            mixed.removeFirst();
            costs[i] = mixed.steps().moves();
        }
        out.add("  and each called in: " + Costs.bestAverageWorst(costs) + " moves");
        int[] falling = new int[n];
        long together = 0;
        for (int i = 0; i < n; i++) {
            falling[i] = n - i;
            for (int below = 2 * i + 1; below < n; below = 2 * below + 1) {
                together++;                     // the rows below this place, so the most it can sink
            }
        }
        out.add("  1,000 who each are more urgent than all before: " + String.format("%,d", sum(inserts(new GenericRecursiveBinaryHeap<>(), falling)))
                + " moves one by one, and never more than " + together + " all at once");
        out.add("  first: O(1); insert: O(1) on average, O(log n) at worst; removeFirst: O(log n); all at once: O(n)");
        out.add("  finding any other patient: O(n), because only the front is in order");
        out.add("  call stack: one call for each row, 10 deep at most for 1,000 patients");
        out.add("  space: O(n), one array and no pointers");
        out.add("  already in Java: java.util.PriorityQueue is such a heap");
        return out.text();
    }
}
