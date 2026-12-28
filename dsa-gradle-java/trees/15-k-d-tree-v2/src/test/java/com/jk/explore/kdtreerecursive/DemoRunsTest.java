package com.jk.explore.kdtreerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveKdTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whichBusStopIsNearest() {
        prints("  a town has six stops, each with an x and a y on the map: Harbour 2,3, School 4,7, Library 5,4, Station 7,2, Market 8,1, Park 9,6");
        prints("  a list would have to measure the way to every stop, and a big city has thousands");
        prints("  sorting them by x alone is no help: a stop with nearly the same x can be far away in y");
    }

    @Test
    void cutTheMapInTwoAgainAndAgain() {
        prints("  Station has the middle x, so a line through it cuts the map into left and right");
        prints("  the left part is cut by y through Library, the right part by y through Park");
        prints("  as (left stop right): ((Harbour Library School) Station (Market Park -))");
    }

    @Test
    void standingAt92() {
        prints("  nearest: Market, after looking at 3 stops of 6");
        prints("  Station's line is 2 away and Market is nearer, so nothing to the left of the line can win");
    }

    @Test
    void standingAt25() {
        prints("  nearest: Harbour, after looking at 4");
        prints("  on this side of Library's line the best is School, but the line is only 1 away");
        prints("  so the other side is looked at too, and Harbour is there");
    }

    @Test
    void stopsOnAPartOfTheMap() {
        prints("  x from 4 to 8 and y from 1 to 4: Station, Library, Market");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 stops all over a city, the middle one first, in 10 rows: best 10, average 15.3, worst 37 stops looked at");
        prints("  1,000 stops on one straight road, added from end to end, in 1,000 rows: best 2, average 501.5, worst 1,000");
        prints("  36 stops in a circle, and you in the middle: 36 looked at, since all are equally far");
        prints("  nearest, in a low tree: best and average O(log n), since it always goes down to the last row; worst O(n)");
        prints("  insert: best O(1), average O(log n), worst O(n) when the tree is a line; all at once, middle first: O(n log n)");
        prints("  call stack: one call for each row, 10 deep in the city and 1,000 on the road");
        prints("  space: O(n), one node for each stop");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Which bus stop is nearest?",
            "Cut the map in two, again and again",
            "Standing at 9,2",
            "Standing at 2,5",
            "Stops on a part of the map",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
