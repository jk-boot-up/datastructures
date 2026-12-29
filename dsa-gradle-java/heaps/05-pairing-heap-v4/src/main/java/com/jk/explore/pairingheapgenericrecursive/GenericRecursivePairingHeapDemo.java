package com.jk.explore.pairingheapgenericrecursive;

/** Follows a help desk that must always know which request is the next to be answered. */
public final class GenericRecursivePairingHeapDemo {

    private GenericRecursivePairingHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursivePairingHeap<Integer> of(int... minutes) {
        GenericRecursivePairingHeap<Integer> heap = new GenericRecursivePairingHeap<>();
        for (int m : minutes) {
            heap.insert(m);
        }
        heap.steps().reset();
        return heap;
    }

    /** Writes a node with the ones below it in brackets: value(below below). */
    static String shape(Node<Integer> node) {
        String out = "" + node.value();
        for (Node<Integer> below = node.below(); below != null; below = below.next()) {
            out += (below == node.below() ? "(" : " ") + shape(below);
        }
        return node.below() == null ? out : out + ")";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A help desk on a busy day");
        out.add("  each request has some minutes left until it must be answered, and the one with the fewest is next");
        out.add("  requests pour in all the time, so taking one in must be quick");
        out.add("  the idea: do as little as possible now, and tidy up only when a request is answered");

        out.heading("A new request is one comparison");
        GenericRecursivePairingHeap<Integer> desk = of(5, 8);
        out.add("  requests with 5 and 8 minutes, as top(those below): " + shape(desk.root()));
        desk.insert(3);
        out.add("  one with 3 minutes comes in, is compared with the top, and goes above it: " + shape(desk.root()));
        desk.insert(9);
        desk.insert(6);
        desk.insert(7);
        out.add("  9, 6 and 7 come in, and each is hung below the 3: " + shape(desk.root()));

        out.heading("Two desks become one");
        GenericRecursivePairingHeap<Integer> other = of(10, 4);
        out.add("  the other desk: " + shape(other.root()));
        desk.steps().reset();
        desk.merge(other);
        out.add("  the two tops are compared, and that is all: " + desk.steps().compares() + " comparison");
        out.add("  " + shape(desk.root()));

        out.heading("The first one leaves a row");
        desk.steps().reset();
        out.add("  " + desk.removeFirst() + " is answered, and 4, 7, 6, 9 and 5 are left in a row");
        out.add("  first in pairs: 4 with 7, 6 with 9, and 5 stays alone");
        out.add("  then from the last pair to the first: 5 with 6, and 4 with 5");
        out.add("  " + desk.steps().compares() + " comparisons, and the row is short again: " + shape(desk.root()));

        out.heading("Answered one after another");
        StringBuilder all = new StringBuilder();
        while (desk.size() > 0) {
            all.append(all.length() > 0 ? ", " : "").append(desk.removeFirst());
        }
        out.add("  " + all);

        out.heading("Any element with an order");
        GenericRecursivePairingHeap<Request> requests = new GenericRecursivePairingHeap<>();
        requests.insert(new Request("Ann", 20));
        requests.insert(new Request("Ben", 5));
        requests.insert(new Request("Cat", 10));
        out.add("  GenericRecursivePairingHeap<Request>: " + requests.removeFirst() + ", then " + requests.removeFirst() + ", then " + requests.removeFirst());

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursivePairingHeap<Integer> many = of(Mixed.order(n));
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            many.steps().reset();
            many.removeFirst();
            costs[i] = many.steps().compares();
            if (i == 0) {
                out.add("  call stack: one call for each pair, so " + many.steps().maxDepth() + " deep for the first of 1,000");
            }
        }
        out.add("  1,000 requests come in, in a mixed order: 1 comparison each, and none for the first");
        out.add("  the first answer after that tidies up everything: " + costs[0] + " comparisons");
        out.add("  all 1,000 answers: " + Costs.bestAverageWorst(costs) + " comparisons");
        out.add("  first, insert and merge: O(1), always");
        out.add("  removeFirst: average O(log n) over many answers, worst O(n) for a single one");
        GenericRecursivePairingHeap<Integer> deep = new GenericRecursivePairingHeap<>();
        for (int i = 0; i < 1_000_000; i++) {
            deep.insert(i);
        }
        try {
            deep.removeFirst();
            throw new AssertionError("half a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  a row of 1,000,000 ends in a StackOverflowError");
        }
        out.add("  space: O(n), two pointers for each request");
        out.add("  already in Java: nothing that can be merged like this");
        return out.text();
    }
}
