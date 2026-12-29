package com.jk.explore.adjacencymatrixgenericrecursive;

/** Follows five friends, who knows whom, and how a piece of news travels between them. */
public final class GenericRecursiveAdjacencyMatrixDemo {

    private static final int ANN = 0;
    private static final int BEN = 1;
    private static final int CAT = 2;
    private static final int DAN = 3;
    private static final int EVE = 4;

    private GenericRecursiveAdjacencyMatrixDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String names(GenericRecursiveAdjacencyMatrix<String> group, int[] numbers) {
        StringBuilder out = new StringBuilder();
        for (int number : numbers) {
            out.append(out.length() > 0 ? ", " : "").append(group.vertex(number));
        }
        return out.toString();
    }

    private static void show(Lines out, GenericRecursiveAdjacencyMatrix<String> group) {
        StringBuilder head = new StringBuilder("       ");
        for (int b = 0; b < group.size(); b++) {
            head.append(" ").append(group.vertex(b));
        }
        out.add(head.toString());
        for (int a = 0; a < group.size(); a++) {
            StringBuilder row = new StringBuilder("    " + group.vertex(a));
            for (int b = 0; b < group.size(); b++) {
                row.append("   ").append(group.hasEdge(a, b) ? "x" : ".");
            }
            out.add(row.toString());
        }
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Who knows whom");
        GenericRecursiveAdjacencyMatrix<String> group = new GenericRecursiveAdjacencyMatrix<>(5);
        for (String name : new String[] {"Ann", "Ben", "Cat", "Dan", "Eve"}) {
            group.addVertex(name);
        }
        group.addEdge(ANN, BEN);
        group.addEdge(ANN, CAT);
        group.addEdge(BEN, CAT);
        group.addEdge(CAT, DAN);
        out.add("  five people, with a row and a column for each, and an x where two know each other");
        show(out, group);

        out.heading("One look is enough");
        out.add("  does Ann know Cat? row Ann, column Cat: " + (group.hasEdge(ANN, CAT) ? "yes" : "no"));
        out.add("  does Ben know Dan? row Ben, column Dan: " + (group.hasEdge(BEN, DAN) ? "yes" : "no"));
        out.add("  one look each, however many people there are");

        out.heading("Every x is there twice");
        group.addEdge(DAN, EVE);
        out.add("  Dan meets Eve, so there is an x in row Dan and one in row Eve");
        show(out, group);
        out.add("  one half of the table is the mirror image of the other");

        out.heading("All friends of one");
        group.steps().reset();
        out.add("  Cat knows " + names(group, group.neighbours(CAT)));
        out.add("  to find them, the whole row is read: " + group.steps().looks() + " looks for 3 friends");

        out.heading("How news travels");
        group.steps().reset();
        out.add("  Ann hears some news, and everybody tells it on: " + names(group, group.reachableFrom(ANN)));
        out.add("  always on to somebody who has not heard it, and one step back when there is nobody");
        out.add("  each row is read once: " + group.steps().looks() + " looks");
        group.removeEdge(CAT, DAN);
        out.add("  Cat and Dan fall out, and now it only gets to " + names(group, group.reachableFrom(ANN)));

        out.heading("Any type of vertex");
        GenericRecursiveAdjacencyMatrix<Person> people = new GenericRecursiveAdjacencyMatrix<>(2);
        people.addVertex(new Person("Ann", "Oslo"));
        people.addVertex(new Person("Ben", "Rome"));
        people.addEdge(0, 1);
        out.add("  GenericRecursiveAdjacencyMatrix<Person>: " + people.vertex(0) + " knows " + people.vertex(people.neighbours(0)[0]));

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveAdjacencyMatrix<String> town = new GenericRecursiveAdjacencyMatrix<>(n);
        for (int i = 0; i < n; i++) {
            town.addVertex("person " + i);
        }
        for (int i = 0; i < n; i++) {
            for (int k = 1; k <= 5; k++) {
                town.addEdge(i, (i + k) % n);           // with those five before and five after: ten friends
            }
        }
        town.steps().reset();
        town.hasEdge(0, 500);
        long one = town.steps().looks();
        town.steps().reset();
        int friends = town.neighbours(0).length;
        out.add("  1,000 people with " + friends + " friends each: do these two know each other? always " + one + " look");
        out.add("  all friends of one: always " + Costs.number(town.steps().looks()) + " looks, also for somebody without friends");
        town.steps().reset();
        town.reachableFrom(0);
        out.add("  news that gets to everybody: " + Costs.number(town.steps().looks()) + " looks");
        out.add("  call stack: one call for each person on the way, " + Costs.number(town.steps().maxDepth()) + " deep here, for a way through everybody");
        out.add("  hasEdge, addEdge and removeEdge: O(1), always");
        out.add("  neighbours: O(n), and reachableFrom: O(n squared), for n people");
        out.add("  space: O(n squared), " + Costs.number((long) n * n) + " cells here, and only " + Costs.number((long) n * friends) + " of them have an x");
        out.add("  good for a small group where many know each other, and bad for a whole country");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
