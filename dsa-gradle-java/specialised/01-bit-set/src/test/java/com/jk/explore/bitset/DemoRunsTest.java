package com.jk.explore.bitset;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = BitSetDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void aRowInACinema() {
        prints("  a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat");
        prints("  0000000000000000  nobody has booked yet, and all 16 seats are in one number");
    }

    @Test
    void bookingASeat() {
        prints("  0001000000000000  seat 3 is booked: turn bit 3 on");
        prints("  1011110010000000  and then the seats 0, 2, 4, 5 and 8");
        prints("  is seat 4 taken? yes; and seat 7? no");
    }

    @Test
    void twoSeatsSideBySide() {
        prints("  the first free seat is 1, but Ann and Ben want to sit together");
        prints("  0100001101111111  turn all bits around: 1 is free now");
        prints("  1000011011111110  and move them one place to the left, so that each seat sees its neighbour");
        prints("  where both have a 1, two seats are free: the first ones are 6 and 7");
    }

    @Test
    void theSameSeatTwice() {
        prints("  Cat comes in the afternoon and in the evening, and wants the same seat");
        prints("  1011110010000000  the afternoon");
        prints("  0100001100000000  the evening");
        prints("  1111111110000000  booked in one of them, or in both; that is one single step for all seats");
        prints("  the first seat that is free both times is 9");
    }

    @Test
    void howManyAreBooked() {
        prints("  turn off the last bit that is on, again and again, until none is left: 6 times, so 6 seats");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  a million seats take 125,000 bytes, and with one byte for each it would be a million");
        prints("  to put two such sets together takes 15,625 steps, for each does 64 seats at once");
        prints("  only each 10,000th seat is free; the next free one is found after: best 16, average 86.8, worst 157 looks");
        prints("  contains, add and remove: always O(1)");
        prints("  nextFree: best O(1), worst O(n / 64); addAll and keepCommon: always O(n / 64)");
        prints("  space: O(n), one bit for each number that could be in the set, whether it is or not");
        prints("  so it is a bad choice for a few very large numbers");
        prints("  already in Java: java.util.BitSet");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"A row in a cinema",
            "Booking a seat",
            "Two seats side by side",
            "The same seat twice",
            "How many are booked?",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
