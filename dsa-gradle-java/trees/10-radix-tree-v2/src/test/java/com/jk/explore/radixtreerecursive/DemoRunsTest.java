package com.jk.explore.radixtreerecursive;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = RecursiveRadixTreeDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void lonelyLetters() {
        prints("  a trie keeps a phone's words as a tree with one letter in each node");
        prints("  for interview it needs nine nodes in a row, though there is nowhere else to go on the way");
    }

    @Test
    void aWholePieceInOneNode() {
        prints("  so keep the letters together until something branches off: (interview*)");
        prints("  internet leaves that piece after inter, so the piece is cut there: (inter(net* view*))");
        prints("  interval goes along one letter further, v: (inter(net* v(al* iew*)))");
        prints("  intern ends in the middle of net, so that is cut as well: (inter(n*(et*) v(al* iew*)))");
        prints("  4 words in 7 nodes, where a trie would need 15");
    }

    @Test
    void isItAWord() {
        prints("  contains(internet) = true, through 3 nodes: inter, n, et");
        prints("  contains(inter) = false: a piece, but not a word");
        prints("  contains(interest) = false: after inter, no piece starts with e");
    }

    @Test
    void whatThePhoneSuggests() {
        prints("  i, n, t, e, r, v: interval, interview");
        prints("  i, n: intern, internet, interval, interview");
        prints("  the letters typed may end in the middle of a piece; then the rest of the piece comes with them");
    }

    @Test
    void aWordTakenOut() {
        prints("  without interval nothing branches after v, so v and iew are one piece again: (inter(n*(et*) view*))");
        prints("  without intern, n and et are too: (inter(net* view*))");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  among 1,000 words of six letters, finding one goes through 3 nodes instead of 6");
        prints("  contains, insert and remove: O(length of the word), since all its letters are still compared");
        prints("  best O(1), when no word starts with its first letter");
        prints("  call stack: one call for each piece and one for the end of the word, 4 deep here");
        prints("  space: 1,111 nodes, where a trie needs 4,111");
        prints("  at worst it needs two nodes for each word, and never more, however long the words are");
        prints("  already in Java: nothing; computers on the internet use such a tree to decide where to send data");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Lonely letters",
            "A whole piece in one node",
            "Is it a word?",
            "What the phone suggests",
            "A word taken out",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
