package com.jk.explore.countminsketchgeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericCountMinSketchDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whichHashtagsAreTrending() {
        prints("  many posts come in every second, each with a hashtag, and we want to know which ones come most often");
        prints("  one counter for each tag would need the names of all tags, and most of them come only once");
    }

    @Test
    void aSmallTableOfCounters() {
        prints("  so take a table that never grows, here with 3 rows and 8 columns");
        prints("  a post with #rain: its hash picks one counter in each row, columns 7, 2 and 2, and each goes up by one");
        prints("    row 0:  0 0 0 0 0 0 0 1");
        prints("    row 1:  0 0 1 0 0 0 0 0");
        prints("    row 2:  0 0 1 0 0 0 0 0");
    }

    @Test
    void tagsShareACounter() {
        prints("  now there were 5 posts with #rain, 4 with #cats, 3 with #cup and 2 with #moon");
        prints("    row 0:  0 0 0 0 0 2 7 5");
        prints("    row 1:  0 0 12 0 2 0 0 0");
        prints("    row 2:  3 2 5 4 0 0 0 0");
        prints("  in row 1, column 2, there are 12: rain, cats and cup share this counter");
    }

    @Test
    void theSmallestOneIsTheBest() {
        prints("  how often was #rain there? its counters are 5, 12 and 5");
        prints("  the others can only make a counter larger, so take the smallest: 5");
        prints("  and #news? its counters are 2, 12 and 3, so the answer is 2");
        prints("  but it was never there! the answer can be too large, but never too small");
    }

    @Test
    void twoCountries() {
        prints("  another country has counted in a table of its own, 2 posts with #rain");
        prints("  just add up the counters, one by one, and #rain has 7");
    }

    @Test
    void whatIsTrendingNow() {
        prints("  100,000 posts with 77,005 different tags, and a table with 4 rows and 2,000 columns");
        prints("  each post gives the new count of its tag, and with 1,000 it goes on the list of trends:");
        prints("    #final 8036, really 8000");
        prints("    #rain 6027, really 6000");
        prints("    #cats 4035, really 4000");
        prints("    #cup 3034, really 3000");
        prints("    #moon 2029, really 2000");
    }

    @Test
    void anyElementWithAHash() {
        prints("  GenericCountMinSketch<Tag>: #rain in Spain 2, in France 1");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 tags that came once, and the answer is too large by: best 21, average 32.2, worst 43");
        prints("  that does not matter for a tag with thousands, so only the large counts can be trusted");
        prints("  asking for 1,000 tags: best 4, average 4.0, worst 4 looks at a counter");
        prints("  add and count: always O(d) for d rows; merge: always O(w d) for w columns");
        prints("  space: O(w d), 8,000 counters here, and it never grows");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Which hashtags are trending?",
            "A small table of counters",
            "Tags share a counter",
            "The smallest one is the best",
            "Two countries",
            "What is trending now?",
            "Any element with a hash",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
