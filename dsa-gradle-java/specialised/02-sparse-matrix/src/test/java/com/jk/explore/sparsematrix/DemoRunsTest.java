package com.jk.explore.sparsematrix;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = SparseMatrixDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whoFollowsWhom() {
        prints("  a row for each user, and a column for each one they may follow");
        prints("  1 is for following, and 2 for following with the bell on, so each post also comes as a message");
        prints("        Ann Ben Cat Dan Eve Fay");
        prints("    Ann  .   1   .   .   2   .");
        prints("    Ben  .   .   1   .   .   .");
        prints("    Cat  1   .   .   .   1   .");
        prints("    Dan  .   .   .   .   .   .");
        prints("    Eve  2   .   .   .   .   .");
        prints("    Fay  .   1   .   .   1   .");
        prints("  36 places, and only 8 of them are not zero");
        prints("  with a million users, there would be a million times a million places, and nearly all of them zero");
    }

    @Test
    void storeOnlyWhatIsThere() {
        prints("  so write down only the entries, one row after another: Ben 1, Eve 2, Cat 1, Ann 1, Eve 1, Ann 2, Ben 1, Eve 1");
        prints("  and where each row begins: 0 2 3 5 5 6 8");
        prints("  Dan begins at 5, and the next row does too, so Dan follows nobody");
    }

    @Test
    void whomDoesFayFollow() {
        prints("  the entries from 6 up to 8: Ben, Eve");
        prints("  does Fay follow Cat? search in this short row: no");
    }

    @Test
    void whoFollowsEve() {
        prints("  the entries of a column are all over the list, so change over the rows and the columns, once");
        prints("  then Eve has a row of her own: Ann, Cat, Fay");
    }

    @Test
    void howMuchIsThereToRead() {
        prints("  posts each day: Ann 3, Ben 1, Cat 4, Dan 9, Eve 2, Fay 5");
        prints("  for each user, add up the posts of all they follow, each times 1 or 2:");
        prints("  Ann 5, Ben 4, Cat 5, Dan 0, Eve 6, Fay 3");
        prints("  Ann: 1 from Ben, and two times 2 from Eve; that took 8 steps, one for each entry, not 36");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 users who follow up to 63 others: 31,020 entries, and a full table would have a million places");
        prints("  1,000 times, does this one follow that one: best 0, average 4.2, worst 6 looks");
        prints("  get: best O(1), average and worst O(log k) for k entries in the row, and in a full table it is always O(1)");
        prints("  all entries of a row: O(k); times: always O(r + e) for r rows and e entries, not O(r c)");
        prints("  of and turned: always O(r + c + e)");
        prints("  space: O(r + e), and nothing for the zeros");
        prints("  the price: for one more entry, all behind it would have to move, so it is made anew from time to time");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Who follows whom",
            "Store only what is there",
            "Whom does Fay follow?",
            "Who follows Eve?",
            "How much is there to read?",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
