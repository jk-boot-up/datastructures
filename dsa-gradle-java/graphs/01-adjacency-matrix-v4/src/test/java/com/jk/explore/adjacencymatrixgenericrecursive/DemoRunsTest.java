package com.jk.explore.adjacencymatrixgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveAdjacencyMatrixDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whoKnowsWhom() {
        prints("  five people, with a row and a column for each, and an x where two know each other");
        prints("        Ann Ben Cat Dan Eve");
        prints("    Ann   .   x   x   .   .");
        prints("    Ben   x   .   x   .   .");
        prints("    Cat   x   x   .   x   .");
        prints("    Dan   .   .   x   .   .");
        prints("    Eve   .   .   .   .   .");
    }

    @Test
    void oneLookIsEnough() {
        prints("  does Ann know Cat? row Ann, column Cat: yes");
        prints("  does Ben know Dan? row Ben, column Dan: no");
        prints("  one look each, however many people there are");
    }

    @Test
    void everyXIsThereTwice() {
        prints("  Dan meets Eve, so there is an x in row Dan and one in row Eve");
        prints("        Ann Ben Cat Dan Eve");
        prints("    Ann   .   x   x   .   .");
        prints("    Ben   x   .   x   .   .");
        prints("    Cat   x   x   .   x   .");
        prints("    Dan   .   .   x   .   x");
        prints("    Eve   .   .   .   x   .");
        prints("  one half of the table is the mirror image of the other");
    }

    @Test
    void allFriendsOfOne() {
        prints("  Cat knows Ann, Ben, Dan");
        prints("  to find them, the whole row is read: 5 looks for 3 friends");
    }

    @Test
    void howNewsTravels() {
        prints("  Ann hears some news, and everybody tells it on: Ann, Ben, Cat, Dan, Eve");
        prints("  always on to somebody who has not heard it, and one step back when there is nobody");
        prints("  each row is read once: 25 looks");
        prints("  Cat and Dan fall out, and now it only gets to Ann, Ben, Cat");
    }

    @Test
    void anyTypeOfVertex() {
        prints("  GenericRecursiveAdjacencyMatrix<Person>: Ann from Oslo knows Ben from Rome");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 people with 10 friends each: do these two know each other? always 1 look");
        prints("  all friends of one: always 1,000 looks, also for somebody without friends");
        prints("  news that gets to everybody: 1,000,000 looks");
        prints("  call stack: one call for each person on the way, 1,000 deep here, for a way through everybody");
        prints("  hasEdge, addEdge and removeEdge: O(1), always");
        prints("  neighbours: O(n), and reachableFrom: O(n squared), for n people");
        prints("  space: O(n squared), 1,000,000 cells here, and only 10,000 of them have an x");
        prints("  good for a small group where many know each other, and bad for a whole country");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Who knows whom",
            "One look is enough",
            "Every x is there twice",
            "All friends of one",
            "How news travels",
            "Any type of vertex",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
