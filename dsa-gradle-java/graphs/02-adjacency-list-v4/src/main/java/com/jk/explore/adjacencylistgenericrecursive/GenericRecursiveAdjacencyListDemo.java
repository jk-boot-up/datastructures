package com.jk.explore.adjacencylistgenericrecursive;

/** Follows a car through a city where every street is a one-way street. */
public final class GenericRecursiveAdjacencyListDemo {

    private static final int STATION = 0;
    private static final int MARKET = 1;
    private static final int MUSEUM = 2;
    private static final int PARK = 3;
    private static final int HARBOUR = 4;
    private static final int CASTLE = 5;

    private GenericRecursiveAdjacencyListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String names(GenericRecursiveAdjacencyList<String> city, int[] numbers) {
        StringBuilder out = new StringBuilder();
        for (int number : numbers) {
            out.append(out.length() > 0 ? ", " : "").append(city.vertex(number));
        }
        return out.toString();
    }

    private static void show(Lines out, GenericRecursiveAdjacencyList<String> city) {
        for (int i = 0; i < city.size(); i++) {
            StringBuilder line = new StringBuilder("    " + city.vertex(i) + ":");
            for (Edge e = city.firstEdge(i); e != null; e = e.next()) {
                line.append(" -> ").append(city.vertex(e.to()));
            }
            out.add(line.toString());
        }
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("One-way streets");
        GenericRecursiveAdjacencyList<String> city = new GenericRecursiveAdjacencyList<>();
        for (String name : new String[] {"Station", "Market", "Museum", "Park", "Harbour", "Castle"}) {
            city.addVertex(name);
        }
        int[][] streets = {{STATION, MARKET}, {STATION, MUSEUM}, {MARKET, PARK}, {MUSEUM, PARK}, {PARK, STATION}, {PARK, HARBOUR},
            {CASTLE, STATION}};
        for (int[] street : streets) {
            city.addEdge(street[0], street[1]);
        }
        out.add("  each place has a list of the streets that begin there");
        show(out, city);
        out.add("  " + city.edges() + " streets, and " + city.edges() + " entries; a table would have 36 cells");

        out.heading("Is there a street");
        city.steps().reset();
        out.add("  from the Station to the Museum? " + (city.hasEdge(STATION, MUSEUM) ? "yes" : "no") + ", after " + city.steps().looks() + " looks into the list of the Station");
        out.add("  and back? " + (city.hasEdge(MUSEUM, STATION) ? "yes" : "no") + ", because these are one-way streets");

        out.heading("Where can I drive");
        city.steps().reset();
        out.add("  from the Station, always straight on, and back only at a dead end: " + names(city, city.reachableFrom(STATION)));
        out.add("  each street is looked at once: " + city.steps().looks() + " looks");
        out.add("  the Castle is not there: a street begins at it, but none leads to it");

        out.heading("How far is it");
        int[] distances = city.distancesFrom(STATION);
        StringBuilder far = new StringBuilder();
        for (int i = 0; i < city.size(); i++) {
            far.append(i > 0 ? ", " : "").append(city.vertex(i)).append(" ").append(distances[i] == -1 ? "never" : distances[i]);
        }
        out.add("  first all places one street away, then two, then three: " + far);

        out.heading("A street is closed");
        city.removeEdge(MARKET, PARK);
        out.add("  no way from the Market to the Park now, so the drive is " + names(city, city.reachableFrom(STATION)));

        out.heading("Any type of vertex");
        GenericRecursiveAdjacencyList<Place> places = new GenericRecursiveAdjacencyList<>();
        places.addVertex(new Place("Castle", 900));
        places.addVertex(new Place("Harbour", 400));
        places.addEdge(0, 1);
        out.add("  GenericRecursiveAdjacencyList<Place>: " + places.vertex(0) + " -> " + places.vertex(places.firstEdge(0).to()));

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveAdjacencyList<String> big = new GenericRecursiveAdjacencyList<>();
        for (int i = 0; i < n; i++) {
            big.addVertex("crossing " + i);
        }
        for (int i = 0; i < n; i++) {
            big.addEdge(i, (i + 1) % n);
            big.addEdge(i, (i + 10) % n);
            big.addEdge(i, (i + 100) % n);
        }
        long[] costs = new long[3 * n];
        int k = 0;
        for (int i = 0; i < n; i++) {
            for (Edge e = big.firstEdge(i); e != null; e = e.next()) {
                big.steps().reset();
                big.hasEdge(i, e.to());
                costs[k++] = big.steps().looks();
            }
        }
        out.add("  1,000 crossings with 3 streets each: is there a street? " + Costs.bestAverageWorst(costs) + " looks");
        big.steps().reset();
        big.reachableFrom(0);
        out.add("  a drive to all of them: " + Costs.number(big.steps().looks()) + " looks, where a table needs 1,000,000");
        out.add("  call stack: one call for each crossing on the way, " + Costs.number(big.steps().maxDepth()) + " deep here");
        for (int i = 1; i < n; i++) {
            big.addEdge(500, i);
        }
        big.steps().reset();
        big.hasEdge(500, n - 1);
        out.add("  a square where a street begins to every other crossing: " + big.steps().looks() + " looks for the last one");
        out.add("  addVertex: O(1) on average; addEdge, hasEdge and removeEdge: best O(1), worst O(d) for d streets that begin there");
        out.add("  reachableFrom and distancesFrom: O(n + e), for n places and e streets");
        GenericRecursiveAdjacencyList<String> road = new GenericRecursiveAdjacencyList<>();
        road.addVertex("a long road");
        for (int i = 1; i < 1_000_000; i++) {
            road.addVertex("");
            road.addEdge(i - 1, i);
        }
        try {
            road.reachableFrom(0);
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  one road through 1,000,000 crossings ends in a StackOverflowError");
        }
        out.add("  space: O(n + e), only for streets that exist");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
