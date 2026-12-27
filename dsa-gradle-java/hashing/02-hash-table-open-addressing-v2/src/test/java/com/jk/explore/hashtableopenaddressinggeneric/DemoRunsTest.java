package com.jk.explore.hashtableopenaddressinggeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericOpenHashTableDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void whereDidIPark() {
        prints("  with cars left anywhere, finding one means walking past half of them on average");
        prints("  here the plate decides the bay: its hash, divided by the number of bays, and the remainder");
    }

    @Test
    void theNextBayAlong() {
        prints("  KAB7 belongs in bay 3, which is free");
        prints("  FOX1 belongs in bay 2, which is free");
        prints("  RED4 belongs in bay 3, which is taken: it parks in bay 4");
        prints("  SUN8 belongs in bay 4, which is taken: it parks in bay 5");
        prints("  bays: 0=- 1=- 2=FOX1 3=KAB7 4=RED4 5=SUN8 6=- 7=-");
        prints("  get(SUN8) = Dan: 2 bays looked at, from bay 4 onwards");
        prints("  get(ZIP3) = null: 5 bays looked at, because a car would not have driven past an empty one");
    }

    @Test
    void aCarLeaves() {
        prints("  RED4 drives off from bay 4, where the search for SUN8 begins");
        prints("  if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5");
        prints("  so the bay is marked as left, and searches walk on past it");
        prints("  bays: 0=- 1=- 2=FOX1 3=KAB7 4=(left) 5=SUN8 6=- 7=-");
        prints("  get(SUN8) = Dan");
        prints("  OWL0 belongs in bay 4, which is free");
        prints("  bays: 0=- 1=- 2=FOX1 3=KAB7 4=OWL0 5=SUN8 6=- 7=-");
    }

    @Test
    void gettingFull() {
        prints("  with 6 of 8 bays taken, the free ones are hard to find");
        prints("  one more car, and there are 16 bays: 6 cars are parked again, and no markers are left");
        prints("  bays: 0=- 1=- 2=FOX1 3=RED4 4=- 5=- 6=- 7=- 8=- 9=- 10=- 11=KAB7 12=OWL0 13=SUN8 14=OWL2 15=OWL3");
    }

    @Test
    void anyKeyWithAHashCode() {
        prints("  GenericOpenHashTable<Permit, String>: the car for Mill Lane 14 is FOX1");
        prints("  equal records have equal hash codes, so a new Permit object finds the old one's entry");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 cars in 2,048 bays, finding one: best 1, average 1.4, worst 14 bays looked at");
        prints("  1,536 cars in 2,048 bays, finding one: best 1, average 2.4, worst 33 bays looked at");
        prints("  1,536 cars, looking for one that is not there: best 1, average 7.3, worst 59 bays looked at");
        prints("  cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4");
        prints("  1,000 plates that look alike, car 0 to car 999: best 1, average 9.8, worst 181 bays looked at");
        prints("  their hashes are neighbours, so they make long rows even when half the bays are free");
        prints("  1,024 plates chosen to have one hash: best 1, average 512.5, worst 1,024 bays looked at");
        prints("  get, put and remove: O(1) on average, O(n) at worst");
        prints("  space: O(n), all of it in arrays, with no pointer for each entry");
        prints("  already in Java: java.util.IdentityHashMap works this way; HashMap uses chains");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Where did I park?",
            "The next bay along",
            "A car leaves",
            "Getting full",
            "Any key with a hash code",
            "Good days and bad days"};
        int from = 0;
        for (String heading : headings) {
            int at = out.indexOf(heading + "\n", from);
            assertTrue(at >= 0, "missing or out of order: " + heading);
            from = at;
        }
    }
}
