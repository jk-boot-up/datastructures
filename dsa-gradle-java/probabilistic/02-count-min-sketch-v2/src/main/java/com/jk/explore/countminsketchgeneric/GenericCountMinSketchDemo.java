package com.jk.explore.countminsketchgeneric;

/** Follows a social network that wants to know which hashtags are trending right now. */
public final class GenericCountMinSketchDemo {

    private GenericCountMinSketchDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static void table(Lines out, GenericCountMinSketch<String> posts) {
        for (int row = 0; row < posts.rows(); row++) {
            StringBuilder line = new StringBuilder("    row " + row + ": ");
            for (int column = 0; column < posts.columns(); column++) {
                line.append(' ').append(posts.counter(row, column));
            }
            out.add(line.toString());
        }
    }

    private static void add(GenericCountMinSketch<String> posts, String tag, int times) {
        for (int i = 0; i < times; i++) {
            posts.add(tag);
        }
    }

    private static String counters(GenericCountMinSketch<String> posts, String tag) {
        return posts.counter(0, posts.column(tag, 0)) + ", " + posts.counter(1, posts.column(tag, 1)) + " and " + posts.counter(2, posts.column(tag, 2));
    }

    /** The tag of each post of one minute: five are popular, and each of the others comes only once. */
    private static String tag(int post) {
        int n = post % 100;
        return n < 8 ? "#final" : n < 14 ? "#rain" : n < 18 ? "#cats" : n < 21 ? "#cup" : n < 23 ? "#moon" : "#tag" + post;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Which hashtags are trending?");
        out.add("  many posts come in every second, each with a hashtag, and we want to know which ones come most often");
        out.add("  one counter for each tag would need the names of all tags, and most of them come only once");

        out.heading("A small table of counters");
        GenericCountMinSketch<String> posts = new GenericCountMinSketch<>(3, 8);
        out.add("  so take a table that never grows, here with 3 rows and 8 columns");
        posts.add("#rain");
        out.add("  a post with #rain: its hash picks one counter in each row, columns " + posts.column("#rain", 0) + ", " + posts.column("#rain", 1)
                + " and " + posts.column("#rain", 2) + ", and each goes up by one");
        table(out, posts);

        out.heading("Tags share a counter");
        add(posts, "#rain", 4);
        add(posts, "#cats", 4);
        add(posts, "#cup", 3);
        add(posts, "#moon", 2);
        out.add("  now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon");
        table(out, posts);
        out.add("  in row 1, column 2, there are 12: rain, cats and cup share this counter");

        out.heading("The smallest one is the best");
        out.add("  how often was #rain there? its counters are " + counters(posts, "#rain"));
        out.add("  the others can only make a counter larger, so take the smallest: " + posts.count("#rain"));
        out.add("  and #news? its counters are " + counters(posts, "#news") + ", so the answer is " + posts.count("#news"));
        out.add("  but it was never there! the answer can be too large, but never too small");

        out.heading("Two countries");
        GenericCountMinSketch<String> abroad = new GenericCountMinSketch<>(3, 8);
        add(abroad, "#rain", 2);
        posts.merge(abroad);
        out.add("  another country has counted in a table of its own, 2 posts with #rain");
        out.add("  just add up the counters, one by one, and #rain has " + posts.count("#rain"));

        out.heading("What is trending now?");
        GenericCountMinSketch<String> minute = new GenericCountMinSketch<>(4, 2000);
        out.add("  100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns");
        out.add("  each post gives the new count of its tag, and with 1,000 it goes on the list of trends:");
        String[] trends = new String[10];
        int n = 0;
        for (int i = 0; i < 100_000; i++) {
            String tag = tag(i);
            if (minute.add(tag) >= 1000) {
                boolean known = false;
                for (int k = 0; k < n; k++) {
                    known |= trends[k].equals(tag);
                }
                if (!known) {
                    trends[n++] = tag;
                }
            }
        }
        int[] real = {8000, 6000, 4000, 3000, 2000};
        for (int k = 0; k < n; k++) {
            out.add("    " + trends[k] + " " + minute.count(trends[k]) + ", really " + real[k]);
        }

        out.heading("Any element with a hash");
        GenericCountMinSketch<Tag> tags = new GenericCountMinSketch<>(3, 50);
        tags.add(new Tag("#rain", "Spain"));
        tags.add(new Tag("#rain", "Spain"));
        tags.add(new Tag("#rain", "France"));
        out.add("  GenericCountMinSketch<Tag>: #rain in Spain " + tags.count(new Tag("#rain", "Spain")) + ", in France " + tags.count(new Tag("#rain", "France")));

        out.heading("Good days and bad days");
        long[] costs = new long[1000];
        for (int i = 0; i < 1000; i++) {
            costs[i] = minute.count("#tag" + (100 * i + 50)) - 1;
        }
        out.add("  1,000 tags that came once, and the answer is too large by: " + Costs.bestAverageWorst(costs));
        out.add("  that does not matter for a tag with thousands, so only the large counts can be trusted");
        for (int i = 0; i < 1000; i++) {
            minute.steps().reset();
            minute.count(tag(i));
            costs[i] = minute.steps().looks();
        }
        out.add("  asking for 1,000 tags: " + Costs.bestAverageWorst(costs) + " looks at a counter");
        out.add("  add and count: always O(d) for d rows; merge: always O(w d) for w columns");
        out.add("  space: O(w d), 8,000 counters here, and it never grows");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
