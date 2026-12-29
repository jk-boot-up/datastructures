package com.jk.explore.sparsematrix;

/** Follows a social network that stores who follows whom. */
public final class SparseMatrixDemo {

    private static final String[] USERS = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay"};

    private SparseMatrixDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    /** The names in a row, or none. */
    private static String names(SparseMatrix matrix, int row) {
        StringBuilder out = new StringBuilder();
        for (int i = matrix.start(row); i < matrix.start(row + 1); i++) {
            out.append(out.length() > 0 ? ", " : "").append(USERS[matrix.column(i)]);
        }
        return out.length() == 0 ? "nobody" : out.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Who follows whom");
        SparseMatrix follows = SparseMatrix.of(6, 6, new Entry(4, 0, 2), new Entry(0, 1, 1), new Entry(5, 4, 1), new Entry(0, 4, 2), new Entry(2, 0, 1),
                new Entry(1, 2, 1), new Entry(5, 1, 1), new Entry(2, 4, 1));
        out.add("  a row for each user, and a column for each one they may follow");
        out.add("  1 is for following, and 2 for following with the bell on, so each post also comes as a message");
        out.add("        Ann Ben Cat Dan Eve Fay");
        for (int r = 0; r < 6; r++) {
            StringBuilder line = new StringBuilder("    " + USERS[r]);
            for (int c = 0; c < 6; c++) {
                line.append("  ").append(follows.get(r, c) == 0 ? "." : follows.get(r, c)).append(' ');
            }
            out.add(line.toString().stripTrailing());
        }
        out.add("  36 places, and only " + follows.entries() + " of them are not zero");
        out.add("  with a million users, there would be a million times a million places, and nearly all of them zero");

        out.heading("Store only what is there");
        StringBuilder entries = new StringBuilder();
        for (int i = 0; i < follows.entries(); i++) {
            entries.append(i > 0 ? ", " : "").append(USERS[follows.column(i)]).append(' ').append(follows.value(i));
        }
        out.add("  so write down only the entries, one row after another: " + entries);
        StringBuilder starts = new StringBuilder();
        for (int r = 0; r <= 6; r++) {
            starts.append(' ').append(follows.start(r));
        }
        out.add("  and where each row begins:" + starts);
        out.add("  Dan begins at " + follows.start(3) + ", and the next row does too, so Dan follows " + names(follows, 3));

        out.heading("Whom does Fay follow?");
        out.add("  the entries from " + follows.start(5) + " up to " + follows.start(6) + ": " + names(follows, 5));
        out.add("  does Fay follow Cat? search in this short row: " + (follows.get(5, 2) == 0 ? "no" : "yes"));

        out.heading("Who follows Eve?");
        SparseMatrix followers = follows.turned();
        out.add("  the entries of a column are all over the list, so change over the rows and the columns, once");
        out.add("  then Eve has a row of her own: " + names(followers, 4));

        out.heading("How much is there to read?");
        int[] posts = {3, 1, 4, 9, 2, 5};
        out.add("  posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5");
        out.add("  for each user, add up the posts of all they follow, each times 1 or 2:");
        StringBuilder sums = new StringBuilder();
        long[] reading = follows.times(posts);
        for (int r = 0; r < 6; r++) {
            sums.append(r > 0 ? ", " : "").append(USERS[r]).append(' ').append(reading[r]);
        }
        out.add("  " + sums);
        out.add("  Ann: 1 from Ben, and two times 2 from Eve; that took " + follows.entries() + " steps, one for each entry, not 36");

        out.heading("Good days and bad days");
        int n = 1000;
        int count = 0;
        for (int r = 0; r < n; r++) {
            count += r % 64;
        }
        Entry[] many = new Entry[count];
        for (int r = 0; r < n; r++) {
            for (int k = 0; k < r % 64; k++) {
                many[--count] = new Entry(r, (7 * r + 13 * k) % n, 1);
            }
        }
        SparseMatrix large = SparseMatrix.of(n, n, many);
        out.add("  1,000 users who follow up to 63 others: " + Costs.number(large.entries()) + " entries, and a full table would have a million places");
        long[] costs = new long[n];
        for (int r = 0; r < n; r++) {
            large.steps().reset();
            large.get(r, (7 * r + 13 * (r % 50)) % n);
            costs[r] = large.steps().looks();
        }
        out.add("  1,000 times, does this one follow that one: " + Costs.bestAverageWorst(costs) + " looks");
        out.add("  get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)");
        out.add("  all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)");
        out.add("  of and turned: always O(r + c + e)");
        out.add("  space: O(r + e), and nothing for the zeros");
        out.add("  the price: for one more entry, all behind it would have to move, so it is made anew from time to time");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
