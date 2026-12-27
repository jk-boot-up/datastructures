package com.jk.explore.btreegenericrecursive;

/** Follows a library catalogue: cards in drawers, and as few drawers to open as possible. */
public final class GenericRecursiveBTreeDemo {

    private GenericRecursiveBTreeDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** Writes a drawer as [its cards], and one with drawers below it as (drawer card drawer ...). */
    static String shape(Node<Integer> node) {
        StringBuilder out = new StringBuilder(node.isLeaf() ? "[" : "(");
        for (int i = 0; i <= node.count(); i++) {
            if (!node.isLeaf()) {
                out.append(shape(node.below(i))).append(i < node.count() ? " " : "");
            }
            if (i < node.count()) {
                out.append(node.key(i)).append(node.isLeaf() && i == node.count() - 1 ? "" : " ");
            }
        }
        return out.append(node.isLeaf() ? "]" : ")").toString();
    }

    private static void costs(Lines out, int most, int n) {
        GenericRecursiveBTree<Integer> tree = new GenericRecursiveBTree<>(most);
        for (int i = 0; i < n; i++) {
            tree.insert(i);
        }
        long[] opens = new long[n];
        long[] compares = new long[n];
        for (int i = 0; i < n; i++) {
            tree.steps().reset();
            tree.contains(i);
            opens[i] = tree.steps().opens();
            compares[i] = tree.steps().compares();
        }
        out.add("  1,000 cards that arrived in order, up to " + most + " in a drawer: " + Costs.bestAverageWorst(opens) + " drawers opened");
        out.add("    cards compared: " + Costs.bestAverageWorst(compares));
        tree.steps().reset();
        tree.contains(n);
        out.add("    call stack: one call for each row, " + tree.steps().maxDepth() + " deep at most");
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A room full of drawers");
        out.add("  a library has a card for every book, in order of the book's number, in drawers along the walls");
        out.add("  walking to a drawer takes long; looking through the cards in an open one is quick");
        out.add("  a search tree with one card in each drawer means ten walks to find one card in 1,000");
        out.add("  so put many cards in each drawer; a disk works the same way, slow to reach a block, quick to read it");

        out.heading("The first drawer");
        GenericRecursiveBTree<Integer> tree = new GenericRecursiveBTree<>(3);
        tree.insert(20);
        tree.insert(10);
        tree.insert(30);
        out.add("  our drawers are small, with room for 3 cards: " + shape(tree.root()));

        out.heading("A full drawer is split");
        tree.insert(40);
        out.add("  card 40 does not fit, so the middle card, 20, goes up, and each half gets its own drawer");
        out.add("  " + shape(tree.root()));
        out.add("  the top drawer now says: below 20, open the left one; above 20, the right one");

        out.heading("The catalogue grows at the top");
        int[] more = {50, 60, 70, 80, 90, 100};
        for (int i = 0; i < more.length; i++) {
            tree.insert(more[i]);
            out.add("  " + more[i] + ": " + shape(tree.root()));
        }
        out.add("  a new row only ever appears at the top, so all the lowest drawers are equally far away");

        out.heading("Finding a card");
        tree.steps().reset();
        out.add("  contains(70) = " + tree.contains(70) + " after opening " + tree.steps().opens() + " drawers");
        tree.steps().reset();
        out.add("  contains(75) = " + tree.contains(75) + " after opening " + tree.steps().opens() + ": below that there is nothing");

        out.heading("Cards taken out");
        tree.remove(90);
        out.add("  without 90: " + shape(tree.root()));
        tree.remove(10);
        out.add("  without 10 its drawer would be empty, so it is joined with the next one: " + shape(tree.root()));
        tree.remove(80);
        out.add("  without 80 the drawers around it are joined as well, up to the top, and a whole row goes away: " + shape(tree.root()));

        out.heading("Any key with an order");
        GenericRecursiveBTree<Book> books = new GenericRecursiveBTree<>(3);
        books.insert(new Book(813, "Emma"));
        books.insert(new Book(510, "Counting"));
        books.insert(new Book(790, "Chess"));
        books.insert(new Book(641, "Soups"));
        out.add("  GenericRecursiveBTree<Book>, ordered by number: " + books);

        out.heading("Good days and bad days");
        costs(out, 3, 1000);
        costs(out, 99, 1000);
        out.add("  about as many cards are compared, but far fewer drawers are opened");
        out.add("  a million cards, up to 99 in a drawer, never need more than 4 drawers");
        out.add("  contains, insert and remove: best O(1), average and worst O(log n), whatever order the cards arrive in");
        out.add("  space: O(n), and every drawer but the top one is always about half full or more");
        out.add("  already in Java: nothing; databases and file systems are where B-trees live");
        return out.text();
    }
}
