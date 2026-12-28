package com.jk.explore.quadtreerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveQuadtreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whichTreesAreOnTheScreen() {
        prints("  the map of a park is 16 wide and 16 high, and has ten trees: Oak 2,3, Ash 12,4, Elm 5,13, Fir 10,11, Yew 3,1, Lime 1,2, Pine 6,2, Birch 2,1, Maple 13,14, Beech 5,6");
        prints("  the screen of a phone shows a part of the map, and has to find the trees on that part");
        prints("  a list would have to look at every tree each time the map moves, and a big park has thousands");
    }

    @Test
    void oneSquareUntilItIsFull() {
        prints("  a square has room for four trees, so at first the whole park is one square: [Oak Ash Elm Fir]");
        prints("  Yew is the fifth, so the square is split into four quarters, and each tree moves to its own");
        prints("  as (south-west south-east north-west north-east): ([Oak Yew] [Ash] [Elm] [Fir])");
    }

    @Test
    void smallSquaresOnlyWhereItIsCrowded() {
        prints("  with all ten trees: (([Oak Yew Lime Birch] [Pine] - [Beech]) [Ash] [Elm] [Fir Maple])");
        prints("  only the south-west was too full, so only the south-west was split again");
    }

    @Test
    void zoomingIn() {
        prints("  zoomed out, there is one number for each quarter: 6, 1, 1, 2");
        prints("  each square knows how many trees it has, so no tree had to be looked at");
        prints("  zoomed in on x from 4 to 11 and y from 0 to 7: Pine, Beech, after opening 5 squares of 9");
        prints("  the crowded corner is not on the screen, so its four trees were never looked at");
    }

    @Test
    void twoTreesAreCutDown() {
        prints("  without Pine and Lime the south-west has four trees left, and they fit in one square again");
        prints("  now: ([Oak Yew Birch Beech] [Ash] [Elm] [Fir Maple])");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 trees all over a map of 1,024 by 1,024 make 713 squares in 7 rows");
        prints("  finding one of them by its place: best 5, average 5.6, worst 7 squares opened");
        prints("  all trees on a screen of 100 by 100: best 8, average 19.9, worst 32");
        prints("  only the number of trees on it: best 8, average 17.7, worst 28");
        prints("  five trees side by side on a map of 1,048,576 by 1,048,576: 19 squares opened to find one of them");
        prints("  they stay together in the same quarter, so the squares are halved again and again");
        prints("  find, insert, remove: best O(1), average O(log n) with trees all over the map, worst O(log s) for a map with a side of s");
        prints("  trees on a screen: best O(1), average the few squares that the screen touches, worst all squares");
        prints("  call stack: one call for each row, 19 deep here, and never more than 30");
        prints("  space: average O(n), worst O(n log s), when crowded places need many rows of squares");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Which trees are on the screen?",
            "One square, until it is full",
            "Small squares only where it is crowded",
            "Zooming in",
            "Two trees are cut down",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
