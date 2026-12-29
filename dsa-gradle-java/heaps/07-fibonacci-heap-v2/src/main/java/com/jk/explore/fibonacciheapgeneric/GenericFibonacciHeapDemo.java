package com.jk.explore.fibonacciheapgeneric;

/** Follows a satnav that knows a time for each town, and finds better times as it checks the roads. */
public final class GenericFibonacciHeapDemo {

    private static final String[] TOWNS = {"Home", "Ash", "Bay", "Cove", "Dale"};
    private static final int[][] ROADS = {{0, 1, 4}, {0, 2, 9}, {1, 2, 3}, {1, 3, 8}, {2, 3, 2}, {2, 4, 7}, {3, 4, 3}};

    private GenericFibonacciHeapDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a node with the ones below it in brackets, and a star when it has lost one. */
    static String shape(Node<Integer> node) {
        String out = node.value() + (node.lostOne() ? "*" : "");
        Node<Integer> below = node.below();
        for (int i = 0; i < node.children(); i++) {
            out += (i == 0 ? "(" : " ") + shape(below);
            below = below.right();
        }
        return node.children() == 0 ? out : out + ")";
    }

    /** All trees, from the one with the smallest top round the ring. */
    private static String trees(GenericFibonacciHeap<Integer> heap) {
        StringBuilder out = new StringBuilder(shape(heap.first()));
        for (Node<Integer> top = heap.first().right(); top != heap.first(); top = top.right()) {
            out.append(" | ").append(shape(top));
        }
        return out.toString();
    }

    /** Checks the roads from the nearest town on, and prints each better time. */
    private static void findTheWay(Lines out) {
        GenericFibonacciHeap<Integer> open = new GenericFibonacciHeap<>();
        Node<Integer>[] towns = nodes(TOWNS.length);
        towns[0] = open.insert(0);
        while (open.size() > 0) {
            int here = 0;
            while (towns[here] != open.first()) {
                here++;
            }
            int time = open.removeFirst();
            for (int[] road : ROADS) {
                if (road[0] != here) {
                    continue;
                }
                int town = road[1];
                int byHere = time + road[2];
                String way = "  " + TOWNS[here] + " in " + time + ": " + TOWNS[town];
                if (towns[town] == null) {
                    towns[town] = open.insert(byHere);
                    out.add(way + " takes " + byHere);
                } else if (byHere < towns[town].value()) {
                    out.add(way + " took " + towns[town].value() + ", and this way takes " + byHere);
                    open.decrease(towns[town], byHere);
                }
            }
        }
        out.add("  the quickest way to Dale takes " + towns[4].value() + " minutes");
    }

    @SuppressWarnings("unchecked")
    private static Node<Integer>[] nodes(int n) {
        return (Node<Integer>[]) new Node<?>[n];
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A satnav looks for the quickest way");
        findTheWay(out);
        out.add("  it always goes on from the nearest town, and it often finds a better time for a town it knows");
        out.add("  so there are few removals, and very many times that become smaller, and those should be quick");

        out.heading("A new time is a tree of its own");
        GenericFibonacciHeap<Integer> heap = new GenericFibonacciHeap<>();
        int[] times = {3, 12, 7, 15, 9, 20, 11, 18, 14};
        Node<Integer>[] nodes = nodes(times.length);
        for (int i = 0; i < times.length; i++) {
            nodes[i] = heap.insert(times[i]);
        }
        out.add("  nine times come in, and each stands alone in a ring: " + trees(heap));
        out.add("  nothing is tidied up; the heap only remembers the smallest, " + heap.first().value());

        out.heading("Tidied up when the first one leaves");
        heap.steps().reset();
        out.add("  " + heap.removeFirst() + " leaves, and trees with equally many right below the top are joined, " + heap.steps().links() + " times");
        out.add("  as top(those below): " + trees(heap));

        out.heading("A time becomes smaller");
        heap.steps().reset();
        heap.decrease(nodes[5], 6);
        out.add("  the 20 becomes a 6, which is less than the 11 above it, so it is taken off: " + heap.steps().cuts() + " cut");
        out.add("  " + trees(heap));
        out.add("  the star says that the 11 has lost one");

        out.heading("Nobody loses two");
        heap.steps().reset();
        heap.decrease(nodes[8], 5);
        out.add("  the 14 becomes a 5 and is taken off, and the 18 below it comes along");
        out.add("  the 11 has now lost a second one, so it is taken off as well: " + heap.steps().cuts() + " cuts");
        out.add("  " + trees(heap));
        out.add("  so a tree always keeps many nodes for its height, and the numbers in the proof are the Fibonacci numbers");
        StringBuilder all = new StringBuilder();
        while (heap.size() > 0) {
            all.append(all.length() > 0 ? ", " : "").append(heap.removeFirst());
        }
        out.add("  taken out one after another: " + all);

        out.heading("Any element with an order");
        GenericFibonacciHeap<Way> ways = new GenericFibonacciHeap<>();
        Node<Way> coast = ways.insert(new Way(50, 40));
        ways.insert(new Way(45, 60));
        out.add("  GenericFibonacciHeap<Way>: the best is " + ways.first().value());
        ways.decrease(coast, new Way(45, 38));
        out.add("  the other way is now just as quick, and shorter, so the best is " + ways.first().value());

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        GenericFibonacciHeap<Integer> big = new GenericFibonacciHeap<>();
        Node<Integer>[] all1000 = nodes(n);
        big.insert(0);
        for (int i = 0; i < n; i++) {
            all1000[i] = big.insert(n + order[i]);
        }
        big.steps().reset();
        big.removeFirst();
        out.add("  1,000 times come in, with nothing to do; the first removal after that joins " + big.steps().links() + " trees");
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.decrease(all1000[i], order[i]);
            costs[i] = big.steps().cuts();
        }
        out.add("  each of the 1,000 becomes smaller: " + Costs.bestAverageWorst(costs) + " cuts");
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.removeFirst();
            costs[i] = big.steps().links();
        }
        out.add("  all 1,000 are taken out: " + Costs.bestAverageWorst(costs) + " trees joined");
        out.add("  first, insert and merge: O(1); decrease: O(1) on average over many");
        out.add("  removeFirst: average O(log n) over many, worst O(n) for a single one");
        out.add("  space: O(n), but four pointers, a number and a mark for each element, so simpler heaps are often quicker");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
