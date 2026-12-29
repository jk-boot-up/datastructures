package com.jk.explore.bloomfiltergeneric;

/** Follows a crawler, a program that reads one web page after another, and wants to read none of them twice. */
public final class GenericBloomFilterDemo {

    private GenericBloomFilterDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String bits(GenericBloomFilter<String> seen) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < seen.size(); i++) {
            out.append(i > 0 && i % 8 == 0 ? " " : "").append(seen.isOn(i) ? '1' : '0');
        }
        return out.toString();
    }

    private static String places(GenericBloomFilter<String> seen, String address) {
        return seen.place(address, 0) + ", " + seen.place(address, 1) + " and " + seen.place(address, 2);
    }

    /** An address for each number. */
    private static String address(int n) {
        return "site-" + n + ".org/page";
    }

    /** Remembers 1,000 addresses, and counts for how many of 10,000 others the answer is a wrong yes. */
    private static int wrong(GenericBloomFilter<String> seen) {
        for (int i = 0; i < 1000; i++) {
            seen.add(address(i));
        }
        int wrong = 0;
        for (int i = 1000; i < 11_000; i++) {
            wrong += seen.mightContain(address(i)) ? 1 : 0;
        }
        return wrong;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Been there already?");
        out.add("  a crawler reads a web page, finds links to others there, reads those, and so on");
        out.add("  it must not read a page twice, so for each link it asks: have I been there already?");
        out.add("  a list of a billion addresses with 50 letters each would take 50 gigabytes");

        out.heading("A row of bits");
        GenericBloomFilter<String> seen = new GenericBloomFilter<>(24, 3);
        out.add("  so take only a row of bits, all of them off:  " + bits(seen));
        for (String address : new String[] {"cats.org", "cake.org", "book.org"}) {
            seen.add(address);
            out.add("  " + address + " gets three places, " + places(seen, address) + ":  " + bits(seen));
        }
        out.add("  the places come from the hash of the address, so they are always the same for the same address");

        out.heading("The answer is no");
        out.add("  dogs.org has the places " + places(seen, "dogs.org") + ", and the first one is off");
        out.add("  so the crawler has been there: " + (seen.mightContain("dogs.org") ? "probably" : "certainly not"));

        out.heading("The answer is yes, probably");
        out.add("  cake.org: all three are on, so the crawler has been there: " + (seen.mightContain("cake.org") ? "probably" : "certainly not"));
        out.add("  food.org has the places " + places(seen, "food.org") + ", and they are on: " + (seen.mightContain("food.org") ? "probably" : "certainly not"));
        out.add("  but it has never been there! cats.org and book.org have turned these bits on");
        out.add("  so now and then a page is left out by mistake, but no page is ever read twice");

        out.heading("Nothing can be taken out");
        out.add("  to forget book.org, its bits would have to go off, but cake.org needs one of them too");

        out.heading("How many bits");
        out.add("  remember 1,000 addresses, and then ask for 10,000 others:");
        out.add("    5 bits for each address and 3 places: " + wrong(new GenericBloomFilter<>(5000, 3)) + " wrong answers");
        out.add("    10 bits and 7 places: " + wrong(new GenericBloomFilter<>(10_000, 7)) + " wrong answers");
        out.add("    20 bits and 14 places: " + wrong(new GenericBloomFilter<>(20_000, 14)) + " wrong answers");
        out.add("  with 10 bits each, a billion addresses take little more than one gigabyte");

        out.heading("Any element with a hash");
        GenericBloomFilter<Page> pages = new GenericBloomFilter<>(100, 7);
        pages.add(new Page("cats.org", 1));
        out.add("  GenericBloomFilter<Page>: page 1 of cats.org? " + (pages.mightContain(new Page("cats.org", 1)) ? "probably" : "certainly not"));
        out.add("  page 2 of cats.org? " + (pages.mightContain(new Page("cats.org", 2)) ? "probably" : "certainly not"));

        out.heading("Good days and bad days");
        GenericBloomFilter<String> web = new GenericBloomFilter<>(10_000, 7);
        wrong(web);
        long[] costs = new long[1000];
        for (int i = 0; i < 1000; i++) {
            web.steps().reset();
            web.mightContain(address(i));
            costs[i] = web.steps().looks();
        }
        out.add("  1,000 addresses it has seen: " + Costs.bestAverageWorst(costs) + " looks at a bit");
        for (int i = 0; i < 1000; i++) {
            web.steps().reset();
            web.mightContain(address(1000 + i));
            costs[i] = web.steps().looks();
        }
        out.add("  1,000 new ones: " + Costs.bestAverageWorst(costs) + " looks at a bit");
        out.add("  add: always O(k) for k places; mightContain: best O(1), average and worst O(k)");
        out.add("  it does not matter how many addresses there are, or how long the list would be");
        out.add("  space: O(m) for m bits, and none for the elements");
        out.add("  already in Java: nothing, but the library Guava has a BloomFilter");
        return out.text();
    }
}
