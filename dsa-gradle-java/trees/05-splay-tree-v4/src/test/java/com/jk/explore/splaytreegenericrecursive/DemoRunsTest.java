package com.jk.explore.splaytreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveSplayTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void someContactsAreCalledMoreThanOthers() {
        prints("  you call Ann every day and the plumber once a year");
        prints("  a tree that keeps all its sides even makes both of them equally hard to find");
        prints("  this one keeps no sides even: it puts whoever you just called at the top");
    }

    @Test
    void sevenContacts() {
        prints("  a new contact goes on top, so from Ann to Gus they make one long line");
        prints("  as (left, name, right): ((((((Ann Ben -) Cat -) Dan -) Eve -) Fay -) Gus -)");
    }

    @Test
    void callingAnn() {
        prints("  Ann is at the bottom, so the search looks at 7 contacts");
        prints("  then 6 turns bring Ann to the top: (- Ann (((- Ben Cat) Dan Eve) Fay Gus))");
        prints("  calling Ann again looks at 1");
        prints("  Ben was just above Ann, sixth from the top, and now needs 4: the whole path became shorter");
    }

    @Test
    void callingTwoOthers() {
        prints("  Dan: ((- Ann (- Ben Cat)) Dan (Eve Fay Gus))");
        prints("  Ann: (- Ann ((- Ben Cat) Dan (Eve Fay Gus)))");
        prints("  those called lately are near the top, and the rest sink slowly");
    }

    @Test
    void someoneWhoIsNotThere() {
        prints("  contains(Bob) = false, and the last contact looked at, Cat, comes to the top");
        prints("  that is a neighbour of Bob, so Bob can go right above: ((Ann Ben -) Bob (- Cat (- Dan (Eve Fay Gus))))");
    }

    @Test
    void aContactDeleted() {
        prints("  Bob comes to the top and is taken off, and the two sides are joined: (Ann Ben (- Cat (- Dan (Eve Fay Gus))))");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveSplayTree<Contact>, ordered by name: Ann on 555 0101, Dan on 555 0102, Gus on 555 0103");
        prints("  at the top, the last one added: Dan on 555 0102");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 contacts typed in from A to Z make a line: calling the first looks at 1,000");
        prints("  calling the same one again looks at 1");
        prints("  calling everyone once, in a mixed order: best 5, average 14.2, worst 214 contacts looked at");
        prints("  1,000 calls, nine in ten to the same five: best 1, average 3.8, worst 19 contacts looked at");
        prints("  contains, insert and remove: best O(1), average O(log n) over many calls, worst O(n) for a single one");
        prints("  call stack: one call for two rows, so 500 calls deep for that line of 1,000");
        prints("  a line of 1,000,000 ends in a StackOverflowError");
        prints("  space: O(n), two pointers for each contact and nothing to keep the tree in shape");
        prints("  the price: even a search changes the tree, so two threads cannot search at the same time");
        prints("  already in Java: nothing; TreeMap keeps its sides even instead");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Some contacts are called more than others",
            "Seven contacts",
            "Calling Ann",
            "Calling two others",
            "Someone who is not there",
            "A contact deleted",
            "Any key with an order",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
