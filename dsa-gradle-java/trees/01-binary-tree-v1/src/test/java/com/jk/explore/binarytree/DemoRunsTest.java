package com.jk.explore.binarytree;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = BinaryTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void everyoneHasTwoParents() {
        prints("  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's");
        prints("  a list cannot show this: after Ruth, who comes next, Omar or Nell?");
        prints("  in a tree each person has a place on the left and a place on the right for the two above them");
        prints("  it holds 6 people in 3 generations, and the root is Ida");
    }

    @Test
    void readingItGenerationByGeneration() {
        prints("  level order: Ida, Ruth, Omar, Nell, Karl, Vera");
    }

    @Test
    void followingOneSideToTheEnd() {
        prints("  pre-order, a person before the parents: Ida, Ruth, Nell, Karl, Omar, Vera");
        prints("  in-order, a person between the parents: Nell, Ruth, Karl, Ida, Omar, Vera");
        prints("  post-order, a person after both parents: Nell, Karl, Ruth, Vera, Omar, Ida");
        prints("  the three take the same path; they differ only in when they write the name down");
    }

    @Test
    void theWayBack() {
        prints("  after Nell the walk must return to Ruth, but Nell has no pointer to Ruth");
        prints("  so it keeps Ida and Ruth waiting on a stack: at most 3 wait at once, one for each generation");
    }

    @Test
    void isKarlInTheFamily() {
        prints("  find(Karl) visits 4 people");
        prints("  find(Zoe) = null, after all 6, because nothing says which side to try");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,023 people with every row full: 1,023 visits, height 10, 10 waiting at most");
        prints("  1,023 people, each with one known parent: 1,023 visits, height 1,023, 1,023 waiting at most");
        prints("  every walk visits every node once: O(n) time in the best, average and worst case");
        prints("  space for the way back: O(height), from about log2(n) in a full tree to n in a chain");
        prints("  a chain of 1,000,000 is no problem: 1,000,000 visits, because the waiting nodes are on the heap");
        prints("  already in Java: nothing general; TreeMap has a tree inside, but does not show it");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Everyone has two parents",
            "Reading it generation by generation",
            "Following one side to the end",
            "The way back",
            "Is Karl in the family?",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
