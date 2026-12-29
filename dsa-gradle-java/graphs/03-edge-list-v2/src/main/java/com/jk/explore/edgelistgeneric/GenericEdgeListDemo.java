package com.jk.explore.edgelistgeneric;

/** Follows the planning of a cable that runs along the roads and reaches five villages. */
public final class GenericEdgeListDemo {

    private static final int ASH = 0;
    private static final int BAY = 1;
    private static final int COVE = 2;
    private static final int DALE = 3;
    private static final int ELM = 4;

    private GenericEdgeListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String road(GenericEdgeList<String> map, Edge e) {
        return map.vertex(e.a()) + "-" + map.vertex(e.b()) + " " + e.length();
    }

    private static String roads(GenericEdgeList<String> map) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < map.edges(); i++) {
            out.append(i > 0 ? ", " : "").append(road(map, map.edge(i)));
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Every road with its length");
        GenericEdgeList<String> map = new GenericEdgeList<>(5);
        for (String name : new String[] {"Ash", "Bay", "Cove", "Dale", "Elm"}) {
            map.addVertex(name);
        }
        map.addEdge(ASH, BAY, 5);
        map.addEdge(COVE, ELM, 9);
        map.addEdge(BAY, COVE, 4);
        map.addEdge(COVE, DALE, 8);
        map.addEdge(DALE, ELM, 6);
        map.addEdge(ASH, COVE, 3);
        map.addEdge(BAY, DALE, 7);
        out.add("  five villages and " + map.edges() + " roads, each with its length in kilometres, just one after another:");
        out.add("  " + roads(map));

        out.heading("Is there a road");
        map.steps().reset();
        out.add("  from Elm to Dale? yes, at place " + map.find(ELM, DALE) + ", after " + map.steps().looks() + " looks from the front");
        map.steps().reset();
        out.add("  from Ash to Elm? " + (map.find(ASH, ELM) == -1 ? "no" : "yes") + ", and to be sure, all " + map.steps().looks() + " have to be looked at");

        out.heading("The shortest road first");
        map.sortByLength();
        out.add("  now the list is sorted by the length: " + roads(map));

        out.heading("The cable gets planned");
        out.add("  each village needs the cable, and it should be as short as possible");
        out.add("  so take the shortest road first, and leave out each road between two that are connected already");
        Edge[] network = map.shortestNetwork();
        int total = 0;
        int next = 0;
        for (int i = 0; i < map.edges(); i++) {
            boolean taken = next < network.length && network[next].equals(map.edge(i));
            if (taken) {
                total += network[next++].length();
            }
            out.add("    " + road(map, map.edge(i)) + ": " + (taken ? "take it" : "leave it out"));
        }
        out.add("  " + network.length + " roads connect five villages, with " + total + " km of cable");

        out.heading("A road is closed");
        map.removeEdge(ASH, COVE);
        out.add("  the road from Ash to Cove is taken out, and the last one in the list goes to its place");
        out.add("  " + roads(map));
        total = 0;
        for (Edge e : map.shortestNetwork()) {
            total += e.length();
        }
        out.add("  sorted and planned again: " + total + " km");

        out.heading("Any type of vertex");
        GenericEdgeList<Village> villages = new GenericEdgeList<>(2);
        villages.addVertex(new Village("Ash", 300));
        villages.addVertex(new Village("Bay", 120));
        villages.addEdge(0, 1, 5);
        out.add("  GenericEdgeList<Village>: " + villages.vertex(villages.edge(0).a()) + " and " + villages.vertex(villages.edge(0).b()) + ", "
                + villages.edge(0).length() + " km");

        out.heading("Good days and bad days");
        int n = 1000;
        int[] order = Mixed.order(n);
        GenericEdgeList<String> land = new GenericEdgeList<>(n + 1);
        for (int i = 0; i <= n; i++) {
            land.addVertex("village " + i);
        }
        for (int i = 0; i < n; i++) {
            land.addEdge(i, i + 1, 1 + order[i]);
        }
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            land.steps().reset();
            land.find(i, i + 1);
            costs[i] = land.steps().looks();
        }
        out.add("  1,000 roads, and each is looked for once: " + Costs.bestAverageWorst(costs) + " looks");
        land.sortByLength();
        out.add("  sorted, the first one has length " + land.edge(0).length() + " and the last one " + land.edge(n - 1).length());
        out.add("  addEdge: O(1) on average, for the entry goes to the end");
        out.add("  find, removeEdge and all roads of one village: best O(1), average and worst O(e) for e roads");
        out.add("  sortByLength: O(e log e); shortestNetwork: O(e log e + n squared) for n villages");
        out.add("  space: O(n + e), just one entry for each road, and nothing is simpler");
        out.add("  good when all roads are needed one after another, and bad when somebody asks about a single one");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
