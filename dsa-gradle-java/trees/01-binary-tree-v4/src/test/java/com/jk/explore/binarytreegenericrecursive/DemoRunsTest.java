package com.jk.explore.binarytreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveBinaryTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void everyoneHasTwoParents() {
        prints("  Ida's parents are Ruth and Omar; Ruth's are Nell and Karl; only Vera is known of Omar's");
        prints("  a list cannot show this: after Ruth, who comes next, Omar or Nell?");
        prints("  in a tree each person has a place on the left and a place on the right for the two above them");
        prints("  it holds 6 people in 3 generations, and the root is Ida 2001");
    }

    @Test
    void readingItGenerationByGeneration() {
        prints("  level order: Ida 2001, Ruth 1972, Omar 1970, Nell 1945, Karl 1941, Vera 1938");
    }

    @Test
    void followingOneSideToTheEnd() {
        prints("  pre-order, a person before the parents: Ida 2001, Ruth 1972, Nell 1945, Karl 1941, Omar 1970, Vera 1938");
        prints("  in-order, a person between the parents: Nell 1945, Ruth 1972, Karl 1941, Ida 2001, Omar 1970, Vera 1938");
        prints("  post-order, a person after both parents: Nell 1945, Karl 1941, Ruth 1972, Vera 1938, Omar 1970, Ida 2001");
        prints("  the three take the same path; they differ only in when they write the name down");
    }

    @Test
    void theWayBack() {
        prints("  inOrder(Ida) calls inOrder(Ruth), which calls inOrder(Nell); each call waits for the one it made");
        prints("  4 calls deep: the 3 generations, and one call that finds nobody");
    }

    @Test
    void isKarlInTheFamily() {
        prints("  find(Karl) visits 4 people");
        prints("  find(Zoe) = null, after all 6, because nothing says which side to try");
    }

    @Test
    void oneTreeAnyType() {
        prints("  GenericRecursiveBinaryTree<Character> for the sum (2 + 3) x 4: post-order gives 2, 3, +, 4, x");
        prints("  a calculator works in that order: both numbers first, and then what to do with them");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,023 people with every row full: 1,023 visits, height 10, 11 calls deep");
        prints("  1,023 people, each with one known parent: 1,023 visits, height 1,023, 1,024 calls deep");
        prints("  every walk visits every node once: O(n) time in the best, average and worst case");
        prints("  space for the way back: O(height), from about log2(n) in a full tree to n in a chain");
        prints("  a chain of 1,000,000 ends in a StackOverflowError; a full tree of that size is only 21 calls deep");
        prints("  already in Java: nothing general; TreeMap has a tree inside, but does not show it");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Everyone has two parents",
            "Reading it generation by generation",
            "Following one side to the end",
            "The way back",
            "Is Karl in the family?",
            "One tree, any type",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
