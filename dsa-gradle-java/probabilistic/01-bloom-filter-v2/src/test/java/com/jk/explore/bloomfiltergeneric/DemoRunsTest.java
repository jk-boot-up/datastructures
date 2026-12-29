package com.jk.explore.bloomfiltergeneric;

import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

/** The numbers the demo prints, and that the README, video and animation quote, are checked here. */
class DemoRunsTest {

    private final String out = GenericBloomFilterDemo.run();

    private void prints(String line) {
        assertTrue(out.contains(line + "\n"), "missing: " + line + "\n" + out);
    }

    @Test
    void beenThereAlready() {
        prints("  a crawler reads a web page, finds links to others there, reads those, and so on");
        prints("  it must not read a page twice, so for each link it asks: have I been there already?");
        prints("  a list of a billion addresses with 50 letters each would take 50 gigabytes");
    }

    @Test
    void aRowOfBits() {
        prints("  so take only a row of bits, all of them off:  00000000 00000000 00000000");
        prints("  cats.org gets three places, 2, 22 and 6:  00100010 00000000 00000010");
        prints("  cake.org gets three places, 11, 3 and 13:  00110010 00010100 00000010");
        prints("  book.org gets three places, 4, 3 and 0:  10111010 00010100 00000010");
        prints("  the places come from the hash of the address, so they are always the same for the same address");
    }

    @Test
    void theAnswerIsNo() {
        prints("  dogs.org has the places 1, 15 and 16, and the first one is off");
        prints("  so the crawler has been there: certainly not");
    }

    @Test
    void theAnswerIsYesProbably() {
        prints("  cake.org: all three are on, so the crawler has been there: probably");
        prints("  food.org has the places 22, 6 and 0, and they are on: probably");
        prints("  but it has never been there! cats.org and book.org have turned these bits on");
        prints("  so now and then a page is left out by mistake, but no page is ever read twice");
    }

    @Test
    void nothingCanBeTakenOut() {
        prints("  to forget book.org, its bits would have to go off, but cake.org needs one of them too");
    }

    @Test
    void howManyBits() {
        prints("  remember 1,000 addresses, and then ask for 10,000 others:");
        prints("    5 bits for each address and 3 places: 1026 wrong answers");
        prints("    10 bits and 7 places: 80 wrong answers");
        prints("    20 bits and 14 places: 0 wrong answers");
        prints("  with 10 bits each, a billion addresses take little more than one gigabyte");
    }

    @Test
    void anyElementWithAHash() {
        prints("  GenericBloomFilter<Page>: page 1 of cats.org? probably");
        prints("  page 2 of cats.org? certainly not");
    }

    @Test
    void goodDaysAndBadDays() {
        prints("  1,000 addresses it has seen: best 7, average 7.0, worst 7 looks at a bit");
        prints("  1,000 new ones: best 1, average 2.0, worst 7 looks at a bit");
        prints("  add: always O(k) for k places; mightContain: best O(1), average and worst O(k)");
        prints("  it does not matter how many addresses there are, or how long the list would be");
        prints("  space: O(m) for m bits, and none for the elements");
        prints("  already in Java: nothing, but the library Guava has a BloomFilter");
    }

    @Test
    void theStoryIsToldInOrder() {
        String[] headings = {"Been there already?",
            "A row of bits",
            "The answer is no",
            "The answer is yes, probably",
            "Nothing can be taken out",
            "How many bits",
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
