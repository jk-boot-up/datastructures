package com.jk.explore.hyperlogloggeneric;

/** Follows the owner of a website who wants to know how many different people have come. */
public final class GenericHyperLogLogDemo {

    private static final String[] NAMES = {"Ann", "Ben", "Cat", "Dan", "Eve", "Fay", "Gus", "Hal", "Ida", "Jon", "Kim", "Leo", "Mia", "Ned", "Oda", "Pam"};

    private GenericHyperLogLogDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String drawers(GenericHyperLogLog<String> site) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < site.drawers(); i++) {
            out.append(i > 0 ? " " : "").append(site.drawer(i));
        }
        return out.toString();
    }

    /** The first 14 bits of a hash, with a space behind the four that pick the drawer. */
    private static String tosses(int hash) {
        StringBuilder out = new StringBuilder();
        for (int i = 0; i < 14; i++) {
            out.append(i == 4 ? " " : "").append(hash >>> 31 - i & 1);
        }
        return out.toString();
    }

    private static GenericHyperLogLog<String> visitors(int from, int to) {
        GenericHyperLogLog<String> site = new GenericHyperLogLog<>(10);
        for (int i = from; i < to; i++) {
            site.add("visitor-" + i);
        }
        return site;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("How many people were here?");
        out.add("  a website wants to know how many different people came today, and many of them come again and again");
        out.add("  so a counter is not enough, and a list of all names would be very long");

        out.heading("Tossing a coin");
        out.add("  somebody says: I have tossed a coin, and there were five zeros in a row before the first one");
        out.add("  that happens only once in 32 times, so they have surely tossed it often");
        out.add("  the hash of a name is like a row of tosses, and always the same one for the same name");

        out.heading("Sixteen drawers");
        GenericHyperLogLog<String> site = new GenericHyperLogLog<>(4);
        out.add("  one number alone could be luck, so take 16 drawers; the first four bits pick the drawer");
        out.add("  in the other bits, find the place of the first one, and the drawer keeps the largest place:");
        for (int i = 0; i < 4; i++) {
            int drawer = site.mixedHash(NAMES[i]) >>> 28;
            site.add(NAMES[i]);
            out.add("    " + NAMES[i] + " " + tosses(site.mixedHash(NAMES[i])) + "  drawer " + drawer + " has " + site.drawer(drawer));
        }
        out.add("  Cat has the first one at place 3, but drawer 7 has a 6 already, so it stays");

        out.heading("Coming again");
        for (int i = 0; i < 100; i++) {
            site.add("Ben");
        }
        out.add("  Ben comes 100 times more: the same hash, the same drawer, the same place, so nothing changes");
        out.add("    " + drawers(site));

        out.heading("How many were there?");
        for (String name : NAMES) {
            site.add(name);
        }
        out.add("  twelve more people come, Eve to Pam:");
        out.add("    " + drawers(site));
        out.add("  6 drawers are still empty, and from that it says: about " + site.estimate() + " people, and there were 16");
        out.add("  with more people, no drawer is empty, and then the numbers in the drawers tell how many there were");

        out.heading("Monday and Tuesday");
        GenericHyperLogLog<String> monday = visitors(0, 60_000);
        GenericHyperLogLog<String> tuesday = visitors(40_000, 100_000);
        out.add("  now with 1,024 drawers: 60,000 people on Monday, and it says " + Costs.number(monday.estimate()));
        out.add("  60,000 on Tuesday, and it says " + Costs.number(tuesday.estimate()));
        monday.merge(tuesday);
        out.add("  20,000 of them came on both days, so do not add up; take the larger number of each two drawers");
        out.add("  both days together: " + Costs.number(monday.estimate()) + ", and there were 100,000");

        out.heading("Any element with a hash");
        GenericHyperLogLog<Visitor> town = new GenericHyperLogLog<>(10);
        town.add(new Visitor("Ann", "Rome"));
        town.add(new Visitor("Ann", "Oslo"));
        town.add(new Visitor("Ann", "Rome"));
        out.add("  GenericHyperLogLog<Visitor>: Ann from Rome, Ann from Oslo, and Ann from Rome again: " + town.estimate() + " people");

        out.heading("Good days and bad days");
        GenericHyperLogLog<String> year = new GenericHyperLogLog<>(10);
        long[] costs = new long[1000];
        for (int i = 0; i < 1000; i++) {
            for (int k = 1; k <= 1000; k++) {
                year.add("visitor-" + (1000 * i + k));
            }
            long real = 1000L * (i + 1);
            costs[i] = Math.abs(year.estimate() - real) * 1000 / real;
        }
        out.add("  a million people come, and after each thousand of them, the number is wrong by so many of 1,000:");
        out.add("    wrong by: " + Costs.bestAverageWorst(costs) + " of 1,000");
        out.add("  with four times as many drawers, the mistakes are about half as large");
        out.add("  add: always O(1), one drawer; estimate and merge: always O(m) for m drawers");
        out.add("  space: O(m), 1,024 bytes here, and it never grows, even with a hundred million people");
        out.add("  already in Java: nothing");
        return out.text();
    }
}
