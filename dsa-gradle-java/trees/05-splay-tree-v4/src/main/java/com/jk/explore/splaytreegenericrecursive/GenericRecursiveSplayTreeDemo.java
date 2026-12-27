package com.jk.explore.splaytreegenericrecursive;

/** Follows a phone that keeps the contacts you call most at the top. */
public final class GenericRecursiveSplayTreeDemo {

    private GenericRecursiveSplayTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes each part of the tree in brackets: (left key right). */
    static String shape(Node<String> node) {
        if (node == null) {
            return "-";
        }
        return node.left() == null && node.right() == null ? node.key()
                : "(" + shape(node.left()) + " " + node.key() + " " + shape(node.right()) + ")";
    }

    /** The contacts a search looks at: those from the top down to the name, or to where it would be. */
    private static int looks(GenericRecursiveSplayTree<String> tree, String name) {
        int n = 0;
        int c = 1;
        for (Node<String> node = tree.root(); node != null && c != 0; node = c < 0 ? node.left() : node.right()) {
            n++;
            c = name.compareTo(node.key());
        }
        return n;
    }

    /** One of 1,000 made-up names, c000 to c999, which are in order. */
    private static String name(int i) {
        return "c" + i / 100 + i / 10 % 10 + i % 10;
    }

    private static GenericRecursiveSplayTree<String> phone(int n) {
        GenericRecursiveSplayTree<String> phone = new GenericRecursiveSplayTree<>();
        for (int i = 0; i < n; i++) {
            phone.insert(name(i));
        }
        return phone;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Some contacts are called more than others");
        out.add("  you call Ann every day and the plumber once a year");
        out.add("  a tree that keeps all its sides even makes both of them equally hard to find");
        out.add("  this one keeps no sides even: it puts whoever you just called at the top");

        out.heading("Seven contacts");
        GenericRecursiveSplayTree<String> phone = new GenericRecursiveSplayTree<>();
        String[] names = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus"};
        for (int i = 0; i < names.length; i++) {
            phone.insert(names[i]);
        }
        out.add("  a new contact goes on top, so from Ann to Gus they make one long line");
        out.add("  as (left, name, right): " + shape(phone.root()));

        out.heading("Calling Ann");
        out.add("  Ann is at the bottom, so the search looks at " + looks(phone, "Ann") + " contacts");
        phone.steps().reset();
        phone.contains("Ann");
        out.add("  then " + phone.steps().turns() + " turns bring Ann to the top: " + shape(phone.root()));
        out.add("  calling Ann again looks at " + looks(phone, "Ann"));
        out.add("  Ben was just above Ann, sixth from the top, and now needs " + looks(phone, "Ben") + ": the whole path became shorter");

        out.heading("Calling two others");
        phone.contains("Dan");
        out.add("  Dan: " + shape(phone.root()));
        phone.contains("Ann");
        out.add("  Ann: " + shape(phone.root()));
        out.add("  those called lately are near the top, and the rest sink slowly");

        out.heading("Someone who is not there");
        boolean found = phone.contains("Bob");
        out.add("  contains(Bob) = " + found + ", and the last contact looked at, " + phone.root().key() + ", comes to the top");
        phone.insert("Bob");
        out.add("  that is a neighbour of Bob, so Bob can go right above: " + shape(phone.root()));

        out.heading("A contact deleted");
        phone.remove("Bob");
        out.add("  Bob comes to the top and is taken off, and the two sides are joined: " + shape(phone.root()));

        out.heading("Any key with an order");
        GenericRecursiveSplayTree<Contact> contacts = new GenericRecursiveSplayTree<>();
        contacts.insert(new Contact("Gus", "555 0103"));
        contacts.insert(new Contact("Ann", "555 0101"));
        contacts.insert(new Contact("Dan", "555 0102"));
        out.add("  GenericRecursiveSplayTree<Contact>, ordered by name: " + contacts);
        out.add("  at the top, the last one added: " + contacts.root().key());

        out.heading("Good days and bad days");
        int n = 1000;
        GenericRecursiveSplayTree<String> tree = phone(n);
        out.add("  1,000 contacts typed in from A to Z make a line: calling the first looks at " + Costs.number(looks(tree, name(0))));
        tree.contains(name(0));
        out.add("  calling the same one again looks at " + looks(tree, name(0)));
        int[] order = Mixed.order(n);
        long[] costs = new long[n];
        for (int i = 0; i < n; i++) {
            costs[i] = looks(tree, name(order[i]));
            tree.contains(name(order[i]));
        }
        out.add("  calling everyone once, in a mixed order: " + Costs.bestAverageWorst(costs) + " contacts looked at");
        for (int i = 0; i < n; i++) {           // nine calls in ten go to one of five favourites
            String name = name(order[i] % 10 == 0 ? order[i] : order[i] % 5 * 200);
            costs[i] = looks(tree, name);
            tree.contains(name);
        }
        out.add("  1,000 calls, nine in ten to the same five: " + Costs.bestAverageWorst(costs) + " contacts looked at");
        out.add("  contains, insert and remove: best O(1), average O(log n) over many calls, worst O(n) for a single one");
        tree = phone(n);
        tree.steps().reset();
        tree.contains(name(0));
        out.add("  call stack: one call for two rows, so " + tree.steps().maxDepth() + " calls deep for that line of 1,000");
        GenericRecursiveSplayTree<Integer> deep = new GenericRecursiveSplayTree<>();
        for (int i = 0; i < 1_000_000; i++) {
            deep.insert(i);
        }
        try {
            deep.contains(0);
            throw new AssertionError("half a million calls fitted on the stack");
        } catch (StackOverflowError e) {
            out.add("  a line of 1,000,000 ends in a StackOverflowError");
        }
        out.add("  space: O(n), two pointers for each contact and nothing to keep the tree in shape");
        out.add("  the price: even a search changes the tree, so two threads cannot search at the same time");
        out.add("  already in Java: nothing; TreeMap keeps its sides even instead");
        return out.text();
    }
}
