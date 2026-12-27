package com.jk.explore.consistenthashringgenericrecursive;

/** Follows a library that shares its books among its branches, on the day a new branch opens. */
public final class GenericRecursiveHashRingDemo {

    static final int BOOKS = 1000;

    private GenericRecursiveHashRingDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static Branch branch(String name) {
        return new Branch(name, 50);
    }

    private static GenericRecursiveHashRing<Branch, String> ring(int pointsPerNode, String... names) {
        GenericRecursiveHashRing<Branch, String> ring = new GenericRecursiveHashRing<>(pointsPerNode);
        for (int i = 0; i < names.length; i++) {
            ring.add(branch(names[i]));
        }
        ring.steps().reset();
        return ring;
    }

    /** Which branch has each of the 1,000 books. */
    private static Branch[] owners(GenericRecursiveHashRing<Branch, String> ring) {
        Branch[] owners = new Branch[BOOKS];
        for (int i = 0; i < BOOKS; i++) {
            owners[i] = ring.nodeFor("book " + i);
        }
        return owners;
    }

    private static String shares(Branch[] owners, String... names) {
        StringBuilder s = new StringBuilder();
        for (int i = 0; i < names.length; i++) {
            int n = 0;
            for (int j = 0; j < owners.length; j++) {
                n += owners[j].equals(branch(names[i])) ? 1 : 0;
            }
            s.append(i > 0 ? ", " : "").append(names[i]).append(' ').append(n);
        }
        return s.toString();
    }

    private static int moved(Branch[] before, Branch[] after) {
        int n = 0;
        for (int i = 0; i < before.length; i++) {
            n += before[i].equals(after[i]) ? 0 : 1;
        }
        return n;
    }

    private static String degrees(long position) {
        return position * 360 / (1L << 32) + " degrees";
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("One branch more, and every book moves");
        int movedByRemainder = 0;
        for (int i = 0; i < BOOKS; i++) {
            long position = GenericRecursiveHashRing.position(("book " + i).hashCode());
            movedByRemainder += position % 3 == position % 4 ? 0 : 1;
        }
        out.add("  1,000 books among 3 branches: the title's hash, divided by 3, and the remainder names the branch");
        out.add("  a fourth branch opens, so now it is divided by 4, and " + movedByRemainder + " of the 1,000 books have to move");

        out.heading("Branches and books on one circle");
        GenericRecursiveHashRing<Branch, String> small = ring(1, "North", "East", "West");
        for (int i = 0; i < small.points(); i++) {
            out.add("  " + small.point(i).node() + " is at " + degrees(small.point(i).position()));
        }
        String[] titles = {"Emma", "Persuasion", "Dubliners"};
        for (int i = 0; i < titles.length; i++) {
            long position = GenericRecursiveHashRing.position(titles[i].hashCode());
            out.add("  " + titles[i] + " is at " + degrees(position) + ", and goes round to " + small.nodeFor(titles[i]));
        }

        out.heading("Fair shares");
        String[] three = {"North", "East", "West"};
        out.add("  with 1 point each: " + shares(owners(small), three) + " books, because the gaps are not equal");
        GenericRecursiveHashRing<Branch, String> ring = ring(100, three);
        Branch[] before = owners(ring);
        out.add("  with 100 points each: " + shares(before, three) + ", because many gaps even out");

        out.heading("The fourth branch opens");
        ring.add(branch("South"));
        Branch[] after = owners(ring);
        String[] four = {"North", "East", "West", "South"};
        out.add("  " + shares(after, four));
        out.add("  " + moved(before, after) + " books move, all of them to South; every other book stays where it was");

        out.heading("A branch closes");
        ring.remove(branch("East"));
        Branch[] last = owners(ring);
        out.add("  " + shares(last, "North", "West", "South"));
        out.add("  " + moved(after, last) + " books move: exactly the ones East had");

        out.heading("Any node, any key");
        GenericRecursiveHashRing<Integer, Integer> machines = new GenericRecursiveHashRing<>(100);
        machines.add(1);
        machines.add(2);
        out.add("  GenericRecursiveHashRing<Integer, Integer>, from a customer's number to a machine: customer 5001 is on machine " + machines.nodeFor(5001));
        out.add("  a branch is found by its name alone, so changing its shelves does not move its books");

        out.heading("Good days and bad days");
        long[] costs = new long[BOOKS];
        for (int i = 0; i < BOOKS; i++) {
            ring.steps().reset();
            ring.nodeFor("book " + i);
            costs[i] = ring.steps().compares();
        }
        out.add("  finding a book's branch among " + ring.points() + " points: " + Costs.bestAverageWorst(costs) + " comparisons");
        out.add("  that is O(log p) for p points, in the best, average and worst case alike");
        out.add("  call stack: " + ring.steps().maxDepth() + " calls at most, because every call halves what is left");
        out.add("  opening or closing one of n branches moves about 1 book in n; with remainders it moves nearly all");
        out.add("  space: O(p); more points mean fairer shares and a bigger array");
        out.add("  already in Java: nothing; java.util.TreeMap and its ceilingEntry can hold the points");
        return out.text();
    }
}
