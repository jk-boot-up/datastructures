package com.jk.explore.hyperlogloggeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericHyperLogLogDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void howManyPeopleWereHere() {
        prints("  a website wants to know how many different people came today, and many of them come again and again");
        prints("  so a counter is not enough, and a list of all names would be very long");
    }

    @Test
    void tossingACoin() {
        prints("  somebody says: I have tossed a coin, and there were five zeros in a row before the first one");
        prints("  that happens only once in 32 times, so they have surely tossed it often");
        prints("  the hash of a name is like a row of tosses, and always the same one for the same name");
    }

    @Test
    void sixteenDrawers() {
        prints("  one number alone could be luck, so take 16 drawers; the first four bits pick the drawer");
        prints("  in the other bits, find the place of the first one, and the drawer keeps the largest place:");
        prints("    Ann 0111 1111111010  drawer 7 has 1");
        prints("    Ben 0111 0000010111  drawer 7 has 6");
        prints("    Cat 0111 0010100100  drawer 7 has 6");
        prints("    Dan 0000 0100000010  drawer 0 has 2");
        prints("  Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays");
    }

    @Test
    void comingAgain() {
        prints("  Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes");
        prints("    2 0 0 0 0 0 0 6 0 0 0 0 0 0 0 0");
    }

    @Test
    void howManyWereThere() {
        prints("  twelve more people come, Eve to Pam:");
        prints("    2 5 0 2 0 3 6 6 0 0 3 1 0 0 2 2");
        prints("  6 drawers are still empty, and from that it says: about 15 people, and there were 16");
        prints("  with more people, no drawer is empty, and then the numbers in the drawers tell how many there were");
    }

    @Test
    void mondayAndTuesday() {
        prints("  now with 1,024 drawers: 60,000 people on Monday, and it says 61,341");
        prints("  60,000 on Tuesday, and it says 56,882");
        prints("  20,000 of them came on both days, so do not add up; take the larger number of each two drawers");
        prints("  both days together: 96,674, and there were 100,000");
    }

    @Test
    void anyElementWithAHash() {
        prints("  GenericHyperLogLog<Visitor>: Ann from Rome, Ann from Oslo, and Ann from Rome again: 2 people");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a million people come, and after each thousand of them, the number is wrong by so many of 1,000:");
        prints("    wrong by: best 0, average 28.2, worst 105 of 1,000");
        prints("  with four times as many drawers, the mistakes are about half as large");
        prints("  add: always O(1), one drawer; estimate and merge: always O(m) for m drawers");
        prints("  space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people");
        prints("  already in Java: nothing");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"How many people were here?",
            "Tossing a coin",
            "Sixteen drawers",
            "Coming again",
            "How many were there?",
            "Monday and Tuesday",
            "Any element with a hash",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
