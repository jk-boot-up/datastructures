package com.jk.explore.disjointsetgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveDisjointSetDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void eightIslandsWithoutABridge() {
        prints("  each island is a group of its own: Ash | Bay | Cove | Dale | Elm | Fern | Glen | Hill");
    }

    @Test
    void bridgesAreBuilt() {
        prints("  Ash and Bay get a bridge, and Bay goes below Ash, as top(those below): Ash(Bay) | Cove | Dale | Elm | Fern | Glen | Hill");
        prints("  Cove and Dale, then Ash and Cove: Ash(Bay Cove(Dale)) | Elm | Fern | Glen | Hill");
        prints("  only the tops are connected, so for two large groups it is still one step");
    }

    @Test
    void canIWalkThere() {
        prints("  from Bay to Dale? go up from both: Ash and Ash, so yes");
        prints("  Dale stood below Cove, and now it points straight at Ash: Ash(Bay Cove Dale) | Elm | Fern | Glen | Hill");
        prints("  from Bay to Elm? go up from both: Ash and Elm, so no");
    }

    @Test
    void theSmallerGroupGoesBelow() {
        prints("  a bridge from Elm to Bay: Elm is alone, and the other group has 4, so Elm goes below Ash");
        prints("  Ash(Bay Cove Dale Elm) | Fern | Glen | Hill");
        prints("  so nobody gets further from the top, except those in the smaller group");
    }

    @Test
    void theWayGetsShorter() {
        prints("  the same islands, but all bridges were built between groups of the same size: Ash(Bay Cove(Dale) Elm(Fern Glen(Hill)))");
        prints("  from Hill to the top it is 3 steps, over Glen and Elm to Ash");
        prints("  and now all three point straight at the top: Ash(Bay Cove(Dale) Elm(Fern) Glen Hill)");
        prints("  the next time, it is 1 step");
    }

    @Test
    void anyTypeOfElement() {
        prints("  GenericRecursiveDisjointSet<Island>: the top of Bay (7 beaches) is Ash (3 beaches)");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,024 islands, always joined in groups of the same size, which is the worst that can happen");
        prints("  each island looks for its top: best 0, average 2.0, worst 10 steps up");
        prints("  call stack: one call for each step and one for the top, 11 deep at most, so it cannot overflow");
        prints("  and once more: best 0, average 1.0, worst 1 steps up");
        prints("  find, connected and join: average almost O(1) over many, worst O(log n) for a single one");
        prints("  without the two rules, the islands could stand in one long line, and then it would be O(n)");
        prints("  space: O(n), two numbers for each island");
        prints("  what it cannot do: take a bridge away again");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Eight islands without a bridge",
            "Bridges are built",
            "Can I walk there",
            "The smaller group goes below",
            "The way gets shorter",
            "Any type of element",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
