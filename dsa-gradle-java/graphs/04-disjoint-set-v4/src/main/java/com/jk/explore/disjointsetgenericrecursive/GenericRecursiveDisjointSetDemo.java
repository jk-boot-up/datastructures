package com.jk.explore.disjointsetgenericrecursive;

/** Follows eight islands that get more and more bridges. */
public final class GenericRecursiveDisjointSetDemo {

    private static final int ASH = 0;
    private static final int BAY = 1;
    private static final int COVE = 2;
    private static final int DALE = 3;
    private static final int ELM = 4;
    private static final int FERN = 5;
    private static final int GLEN = 6;
    private static final int HILL = 7;

    private GenericRecursiveDisjointSetDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes an island with the ones right below it in brackets. */
    static String shape(GenericRecursiveDisjointSet<String> sea, int top) {
        String below = "";
        for (int i = 0; i < sea.size(); i++) {
            if (i != top && sea.above(i) == top) {
                below += (below.isEmpty() ? "" : " ") + shape(sea, i);
            }
        }
        return sea.element(top) + (below.isEmpty() ? "" : "(" + below + ")");
    }

    private static String groups(GenericRecursiveDisjointSet<String> sea) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < sea.size(); i++) {
            if (sea.above(i) == i) {
                out.append(out.length() > 0 ? " | " : "").append(shape(sea, i));
            }
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Eight islands without a bridge");
        GenericRecursiveDisjointSet<String> sea = new GenericRecursiveDisjointSet<>(8);
        for (String name : new String[] {"Ash", "Bay", "Cove", "Dale", "Elm", "Fern", "Glen", "Hill"}) {
            sea.add(name);
        }
        out.add("  each island is a group of its own: " + groups(sea));

        out.heading("Bridges are built");
        sea.join(ASH, BAY);
        out.add("  Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): " + groups(sea));
        sea.join(COVE, DALE);
        sea.join(ASH, COVE);
        out.add("  Cove and Dale, then Ash and Cove: " + groups(sea));
        out.add("  only the tops are connected, so for two large groups it is still one step");

        out.heading("Can I walk there");
        out.add("  from Bay to Dale? go up from both: Ash and Ash, so " + (sea.connected(BAY, DALE) ? "yes" : "no"));
        out.add("  Dale stood below Cove, and now it points straight at Ash: " + groups(sea));
        out.add("  from Bay to Elm? go up from both: Ash and Elm, so " + (sea.connected(BAY, ELM) ? "yes" : "no"));

        out.heading("The smaller group goes below");
        out.add("  a bridge from Elm to Bay: Elm is alone, and the other group has " + sea.members(BAY) + ", so Elm goes below Ash");
        sea.join(ELM, BAY);
        out.add("  " + groups(sea));
        out.add("  so nobody gets further from the top, except those in the smaller group");

        out.heading("The way gets shorter");
        GenericRecursiveDisjointSet<String> other = new GenericRecursiveDisjointSet<>(8);
        for (int i = 0; i < 8; i++) {
            other.add(sea.element(i));
        }
        other.join(ASH, BAY);
        other.join(COVE, DALE);
        other.join(ASH, COVE);
        other.join(ELM, FERN);
        other.join(GLEN, HILL);
        other.join(ELM, GLEN);
        other.join(ASH, ELM);
        out.add("  the same islands, but all bridges were built between groups of the same size: " + groups(other));
        other.steps().reset();
        other.find(HILL);
        out.add("  from Hill to the top it is " + other.steps().ups() + " steps, over Glen and Elm to Ash");
        out.add("  and now all three point straight at the top: " + groups(other));
        other.steps().reset();
        other.find(HILL);
        out.add("  the next time, it is " + other.steps().ups() + " step");

        out.heading("Any type of element");
        GenericRecursiveDisjointSet<Island> islands = new GenericRecursiveDisjointSet<>(2);
        islands.add(new Island("Ash", 3));
        islands.add(new Island("Bay", 7));
        islands.join(0, 1);
        out.add("  GenericRecursiveDisjointSet<Island>: the top of " + islands.element(1) + " is " + islands.element(islands.find(1)));

        out.heading("Good days and bad days");
        int n = 1024;
        GenericRecursiveDisjointSet<String> many = new GenericRecursiveDisjointSet<>(n);
        for (int i = 0; i < n; i++) {
            many.add("island " + i);
        }
        for (int half = 1; half < n; half *= 2) {
            for (int i = 0; i < n; i += 2 * half) {
                many.join(i, i + half);
            }
        }
        out.add("  1,024 islands, always joined in groups of the same size, which is the worst that can happen");
        long[] costs = new long[n];
        for (int round = 1; round <= 2; round++) {
            many.steps().reset();
            int deepest = 0;
            for (int i = 0; i < n; i++) {
                many.steps().reset();
                many.find(n - 1 - i);
                costs[i] = many.steps().ups();
                deepest = Math.max(deepest, many.steps().maxDepth());
            }
            out.add("  " + (round == 1 ? "each island looks for its top: " : "and once more: ") + Costs.bestAverageWorst(costs) + " steps up");
            if (round == 1) {
                out.add("  call stack: one call for each step and one for the top, " + deepest + " deep at most, so it cannot overflow");
            }
        }
        out.add("  find, connected and join: average almost O(1) over many, worst O(log n) for a single one");
        out.add("  without the two rules, the islands could stand in one long line, and then it would be O(n)");
        out.add("  space: O(n), two numbers for each island");
        out.add("  what it cannot do: take a bridge away again");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
