package com.jk.explore.adjacencylistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveAdjacencyListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void oneWayStreets() {
        prints("  each place has a list of the streets that begin there");
        prints("    Station: -> Market -> Museum");
        prints("    Market: -> Park");
        prints("    Museum: -> Park");
        prints("    Park: -> Station -> Harbour");
        prints("    Harbour:");
        prints("    Castle: -> Station");
        prints("  7 streets, and 7 entries; a table would have 36 cells");
    }

    @Test
    void isThereAStreet() {
        prints("  from the Station to the Museum? yes, after 2 looks into the list of the Station");
        prints("  and back? no, because these are one-way streets");
    }

    @Test
    void whereCanIDrive() {
        prints("  from the Station, always straight on, and back only at a dead end: Station, Market, Park, Harbour, Museum");
        prints("  each street is looked at once: 6 looks");
        prints("  the Castle is not there: a street begins at it, but none leads to it");
    }

    @Test
    void howFarIsIt() {
        prints("  first all places one street away, then two, then three: Station 0, Market 1, Museum 1, Park 2, Harbour 3, Castle never");
    }

    @Test
    void aStreetIsClosed() {
        prints("  no way from the Market to the Park now, so the drive is Station, Market, Museum, Park, Harbour");
    }

    @Test
    void anyTypeOfVertex() {
        prints("  GenericRecursiveAdjacencyList<Place>: Castle (900 visitors) -> Harbour (400 visitors)");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 crossings with 3 streets each: is there a street? best 1, average 2.0, worst 3 looks");
        prints("  a drive to all of them: 3,000 looks, where a table needs 1,000,000");
        prints("  call stack: one call for each crossing on the way, 1,000 deep here");
        prints("  a square where a street begins to every other crossing: 999 looks for the last one");
        prints("  addVertex: O(1) on average; addEdge, hasEdge and removeEdge: best O(1), worst O(d) for d streets that begin there");
        prints("  reachableFrom and distancesFrom: O(n + e), for n places and e streets");
        prints("  one road through 1,000,000 crossings ends in a StackOverflowError");
        prints("  space: O(n + e), only for streets that exist");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"One-way streets",
            "Is there a street",
            "Where can I drive",
            "How far is it",
            "A street is closed",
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
