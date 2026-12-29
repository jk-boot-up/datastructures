package com.jk.explore.persistentlistgenericrecursive;

/** Follows somebody who writes a letter, and wants to be able to go back to every earlier state of it. */
public final class GenericRecursivePersistentListDemo {

    private GenericRecursivePersistentListDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String text(GenericRecursivePersistentList<String> letter) {
        StringBuilder out = new StringBuilder();
        for (var node = letter.head(); node != null; node = node.next()) {
            out.append(out.length() > 0 ? " / " : "").append(node.value());
        }
        return out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Going back to yesterday");
        out.add("  a letter is changed again and again, and we want to be able to go back to every earlier state");
        out.add("  a full copy before each change: with 1,000 lines and 1,000 changes, that is a million lines");

        out.heading("A list that never changes");
        GenericRecursivePersistentList<String> first = new GenericRecursivePersistentList<String>().withFirst("Yours, Ann").withFirst("how are you?").withFirst("Dear Ben,");
        out.add("  so never change a list, but make a new one that uses as much as it can of the old one");
        out.add("  first:  " + text(first));

        out.heading("One more line at the front");
        first.steps().reset();
        GenericRecursivePersistentList<String> second = first.withFirst("Monday");
        out.add("  second: " + text(second));
        out.add("  1 new node leads to the old first one: " + first.steps().copies() + " made, " + (second.size() - first.steps().copies()) + " shared");
        out.add("  first:  " + text(first));
        out.add("  it does not even know that there is one more node in front of it");

        out.heading("Changing a line");
        first.steps().reset();
        GenericRecursivePersistentList<String> third = second.with(2, "come to tea!");
        out.add("  third:  " + text(third));
        out.add("  the new line needs a new node, and the node before it must lead to the new one, so it is made again too");
        out.add("  and so on up to the front: " + first.steps().copies() + " made, " + (third.size() - first.steps().copies()) + " shared, the one behind the change");

        out.heading("Taking a line out, and putting one in");
        first.steps().reset();
        GenericRecursivePersistentList<String> fourth = third.without(0);
        long made = first.steps().copies();
        out.add("  fourth: " + text(fourth));
        out.add("  the first line is taken out: " + made + " made, all others shared");
        first.steps().reset();
        GenericRecursivePersistentList<String> fifth = fourth.withInserted(2, "Bring Cat!");
        out.add("  fifth:  " + text(fifth));
        out.add("  one more line at place 2: " + first.steps().copies() + " made, " + (fifth.size() - first.steps().copies()) + " shared");

        out.heading("Everything is still there");
        out.add("  first:  " + text(first));
        out.add("  second: " + text(second));
        out.add("  third:  " + text(third));
        out.add("  to undo a change is just to take the list before it, and that takes no time at all");
        out.add("  a node that no list needs any more is removed by Java on its own");

        out.heading("Any type of value");
        GenericRecursivePersistentList<Line> lines = new GenericRecursivePersistentList<Line>().withFirst(new Line("Yours", "Ann")).withFirst(new Line("Hello!", "Ben"));
        GenericRecursivePersistentList<Line> changed = lines.with(0, new Line("Hello you!", "Cat"));
        out.add("  GenericRecursivePersistentList<Line>: " + lines.get(0).text() + " by " + lines.get(0).author() + ", then " + changed.get(0).text() + " by "
                + changed.get(0).author());

        out.heading("How deep the calls go");
        GenericRecursivePersistentList<Integer> deep = new GenericRecursivePersistentList<>();
        for (int i = 0; i < 1_000_000; i++) {
            deep = deep.withFirst(i);
        }
        try {
            deep.with(999_999, 0);
            throw new AssertionError("a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  changing the last of 1,000,000 lines: StackOverflowError, one waiting call for each node");
        }
        out.add("  a loop has no such limit, so long lists are changed with loops");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursivePersistentList<Integer> big = new GenericRecursivePersistentList<>();
        for (int i = 0; i < n; i++) {
            big = big.withFirst(i);
        }
        int[] order = Mixed.order(n);
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.with(order[i], 0);
            costs[i] = big.steps().copies();
        }
        out.add("  1,000 lines, and each is changed once: " + Costs.bestAverageWorst(costs) + " nodes made");
        out.add("  a full copy would make 1,000 each time, so a change near the front is nearly free");
        out.add("  withFirst and withoutFirst: always O(1)");
        out.add("  get, with, withInserted and without: best O(1) at the front, average and worst O(n)");
        out.add("  space: O(n) for the first list, and for each change only the nodes that it makes");
        out.add("  and O(n) of call stack while a node at the end is changed");
        out.add("  already in Java: nothing; List.of never changes either, but each new list is a full copy");
        return out.text();
    }
}
