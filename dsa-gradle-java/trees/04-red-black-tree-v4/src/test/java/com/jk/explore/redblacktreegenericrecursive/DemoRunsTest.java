package com.jk.explore.redblacktreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericRecursiveRedBlackTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aDictionaryTypedInFromAToZ() {
        prints("  in a plain search tree, every new word would hang to the right of the last");
        prints("  the tree would be one long line, and the last word would take a look at every other");
    }

    @Test
    void twoColoursTwoRules() {
        prints("  every word is red or black");
        prints("  a red word never has a red word directly below it");
        prints("  every way down from the top passes the same number of black words");
        prints("  so one way can be at most twice as long as another: black, red, black, red beside black, black");
    }

    @Test
    void newWordsComeInRed() {
        prints("  a red word does not change the number of black ones, so only the first rule can break");
        prints("  ant and bee, as (left, word, right), with a star for red: (- ant bee*)");
    }

    @Test
    void twoRedsInARowTurn() {
        prints("  cat comes below bee, and both are red, so bee comes up and turns black");
        prints("  (ant* bee cat*)");
    }

    @Test
    void redsOnBothSidesChangeColours() {
        prints("  dog comes below cat, and both are red, but ant is red as well");
        prints("  ant and cat turn black, and nothing has to move: (ant bee (- cat dog*))");
    }

    @Test
    void theNextWords() {
        prints("  eel: (ant bee (cat* dog eel*))");
        prints("  fox: (ant bee (cat dog* (- eel fox*)))");
        prints("  gnu: (ant bee (cat dog* (eel* fox gnu*)))");
        prints("  hen: ((ant bee* cat) dog (eel fox* (- gnu hen*)))");
        prints("  8 words in 4 rows, with 2 black words on every way down");
        prints("  hen, the last word typed in, is found after 4 comparisons");
    }

    @Test
    void wordsTakenOut() {
        prints("  hen is red, so it just goes: ((ant bee* cat) dog (eel fox* gnu))");
        prints("  ant is black, so the ways through it are now one black short, and colours change to make up for it");
        prints("  ((- bee cat*) dog (eel fox* gnu))");
    }

    @Test
    void anyKeyWithAnOrder() {
        prints("  GenericRecursiveRedBlackTree<Entry>, ordered by the word: elm = another tree, ivy = a climber, oak = a tree");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 words that arrived in a mixed order: best 1, average 9.2, worst 12 comparisons");
        prints("  1,000 words that arrived from A to Z: best 1, average 9.4, worst 17 comparisons");
        prints("  a plain search tree needs 1,000 comparisons for the last of those");
        prints("  turns made: 580 for the mixed words and 983 for the sorted ones, never more than two for each new word");
        prints("  contains, insert and remove: O(log n) on average and at worst; best O(1), when the first word is the one sought");
        prints("  call stack: 18 calls deep to look for a word beyond the last one");
        prints("  it cannot overflow: a million words never make more than 39 rows");
        prints("  space: O(n), two pointers and one colour for each word");
        prints("  already in Java: java.util.TreeMap and TreeSet are red-black trees");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A dictionary typed in from A to Z",
            "Two colours, two rules",
            "New words come in red",
            "Two reds in a row: turn",
            "Reds on both sides: change colours",
            "The next words",
            "Words taken out",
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
