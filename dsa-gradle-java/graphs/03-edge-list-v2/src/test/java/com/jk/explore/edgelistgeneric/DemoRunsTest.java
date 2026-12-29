package com.jk.explore.edgelistgeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericEdgeListDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void everyRoadWithItsLength() {
        prints("  five villages and 7 roads, each with its length in kilometres, just one after another:");
        prints("  Ash-Bay 5, Cove-Elm 9, Bay-Cove 4, Cove-Dale 8, Dale-Elm 6, Ash-Cove 3, Bay-Dale 7");
    }

    @Test
    void isThereARoad() {
        prints("  from Elm to Dale? yes, at place 4, after 5 looks from the front");
        prints("  from Ash to Elm? no, and to be sure, all 7 have to be looked at");
    }

    @Test
    void theShortestRoadFirst() {
        prints("  now the list is sorted by the length: Ash-Cove 3, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8, Cove-Elm 9");
    }

    @Test
    void theCableGetsPlanned() {
        prints("  each village needs the cable, and it should be as short as possible");
        prints("  so take the shortest road first, and leave out each road between two that are connected already");
        prints("    Ash-Cove 3: take it");
        prints("    Bay-Cove 4: take it");
        prints("    Ash-Bay 5: leave it out");
        prints("    Dale-Elm 6: take it");
        prints("    Bay-Dale 7: take it");
        prints("    Cove-Dale 8: leave it out");
        prints("    Cove-Elm 9: leave it out");
        prints("  4 roads connect five villages, with 20 km of cable");
    }

    @Test
    void aRoadIsClosed() {
        prints("  the road from Ash to Cove is taken out, and the last one in the list goes to its place");
        prints("  Cove-Elm 9, Bay-Cove 4, Ash-Bay 5, Dale-Elm 6, Bay-Dale 7, Cove-Dale 8");
        prints("  sorted and planned again: 22 km");
    }

    @Test
    void anyTypeOfVertex() {
        prints("  GenericEdgeList<Village>: Ash (300 people) and Bay (120 people), 5 km");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 roads, and each is looked for once: best 1, average 500.5, worst 1,000 looks");
        prints("  sorted, the first one has length 1 and the last one 1000");
        prints("  addEdge: O(1) on average, for the entry goes to the end");
        prints("  find, removeEdge and all roads of one village: best O(1), average and worst O(e) for e roads");
        prints("  sortByLength: O(e log e); shortestNetwork: O(e log e + n squared) for n villages");
        prints("  space: O(n + e), just one entry for each road, and nothing is simpler");
        prints("  good when all roads are needed one after another, and bad when somebody asks about a single one");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Every road with its length",
            "Is there a road",
            "The shortest road first",
            "The cable gets planned",
            "A road is closed",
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
