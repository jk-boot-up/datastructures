package com.jk.explore.leftistheapgenericrecursive;

/** Follows two hospitals whose waiting lists become one. */
public final class GenericRecursiveLeftistHeapDemo {

    private GenericRecursiveLeftistHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveLeftistHeap<Integer> of(int... urgencies) {
        GenericRecursiveLeftistHeap<Integer> heap = new GenericRecursiveLeftistHeap<>();
        for (int urgency : urgencies) {
            heap.insert(urgency);
        }
        heap.steps().reset();
        return heap;
    }

    /** Writes each part of the tree in brackets, (left urgency right). */
    static String shape(Node<Integer> node) {
        return node == null ? "-" : node.left() == null && node.right() == null ? "" + node.value()
                : "(" + shape(node.left()) + " " + node.value() + " " + shape(node.right()) + ")";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("One of two hospitals closes");
        out.add("  two hospitals call in the most urgent patient first, 1 before 9, and tonight one of them closes");
        out.add("  all its patients move to the other one, and there must be one waiting list");
        out.add("  a heap in an array would let them in one by one, and for 1,000 patients that is 1,000 insertions");

        out.heading("A heap with pointers");
        GenericRecursiveLeftistHeap<Integer> north = of(4, 7, 5, 9);
        GenericRecursiveLeftistHeap<Integer> south = of(3, 8, 6);
        out.add("  North, as (left urgency right): " + shape(north.root()));
        out.add("  South: " + shape(south.root()));
        out.add("  nobody is more urgent than the one above, as in every heap");

        out.heading("One side is always short");
        out.add("  the rule: an empty place is never nearer on the left than on the right");
        out.add("  so whoever always goes right is soon at the end: with 1,000,000 patients, after 19 at most");

        out.heading("The two lists are merged");
        north.merge(south);
        out.add("  only the two right sides are walked, and the more urgent one goes above: " + north.steps().compares() + " comparisons");
        out.add("  " + shape(north.root()));
        out.add("  on the way back, where the right side has become the longer one, the two sides change places");

        out.heading("Everything is a merge");
        north.steps().reset();
        north.insert(2);
        out.add("  a new patient with a 2 is a heap of one, and is merged: " + north.steps().compares() + " comparison, " + shape(north.root()));
        north.steps().reset();
        out.add("  " + north.removeFirst() + " is called in, and the two parts below are merged: " + north.steps().compares() + " comparisons, " + shape(north.root()));
        StringBuilder all = new StringBuilder();
        while (north.size() > 0) {
            all.append(all.length() > 0 ? ", " : "").append(north.removeFirst());
        }
        out.add("  called in one after another: " + all);

        out.heading("Any element with an order");
        GenericRecursiveLeftistHeap<Patient> one = new GenericRecursiveLeftistHeap<>();
        GenericRecursiveLeftistHeap<Patient> two = new GenericRecursiveLeftistHeap<>();
        one.insert(new Patient("Ann", 6));
        one.insert(new Patient("Ben", 4));
        two.insert(new Patient("Cat", 2));
        one.merge(two);
        out.add("  GenericRecursiveLeftistHeap<Patient>, merged from two: " + one.removeFirst() + ", then " + one.removeFirst() + ", then " + one.removeFirst());

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(2 * n);
        GenericRecursiveLeftistHeap<Integer> a = new GenericRecursiveLeftistHeap<>();
        GenericRecursiveLeftistHeap<Integer> b = new GenericRecursiveLeftistHeap<>();
        long[] put = new long[n];
        long[] costs = new long[2 * n];
        for (int i = 0; i < n; i++) {
            a.steps().reset();
            a.insert(order[i]);
            put[i] = a.steps().compares();
            b.insert(order[n + i]);
        }
        out.add("  1,000 patients in a mixed order, each put in: " + Costs.bestAverageWorst(put) + " comparisons");
        a.steps().reset();
        a.merge(b);
        out.add("  two lists of 1,000 merged: " + a.steps().compares() + " comparisons, instead of 1,000 insertions");
        a.steps().reset();
        int deepest = 0;
        for (int i = 0; i < 2 * n; i++) {
            a.steps().reset();
            a.removeFirst();
            costs[i] = a.steps().compares();
            deepest = Math.max(deepest, a.steps().maxDepth());
        }
        out.add("  the 2,000 called in, one after another: " + Costs.bestAverageWorst(costs) + " comparisons");
        out.add("  first: O(1); merge, insert and removeFirst: O(log n) at worst, whatever the order of arrival");
        out.add("  call stack: one call for each step along the right sides, " + deepest + " deep at most here, so it cannot overflow");
        out.add("  space: O(n), two pointers and one number for each patient, where a heap in an array needs neither");
        out.add("  already in Java: nothing that can be merged like this");
        return out.text();
    }
}
