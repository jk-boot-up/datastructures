package com.jk.explore.hashtableopenaddressinggeneric;

/** Follows a car park where a number plate gives the bay, and a driver whose bay is taken tries the next. */
public final class GenericOpenHashTableDemo {

    private GenericOpenHashTableDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String bays(GenericOpenHashTable<String, String> park) {
        StringBuilder s = new StringBuilder("  bays:");
        for (int i = 0; i < park.capacity(); i++) {
            s.append(' ').append(i).append('=').append(park.slot(i).isEmpty() ? "-" : park.slot(i));
        }
        return s.toString();
    }

    private static void arrive(GenericOpenHashTable<String, String> park, String plate, String driver, Lines out) {
        park.put(plate, driver);
        int home = park.homeOf(plate);
        int bay = park.slotOf(plate);
        out.add("  " + plate + " belongs in bay " + home + (home == bay ? ", which is free" : ", which is taken: it parks in bay " + bay));
    }

    /** One of 1,024 different plates that all have the same hash: "Aa" and "BB" count the same. */
    static String unluckyPlate(int i) {
        StringBuilder s = new StringBuilder();
        for (int bit = 0; bit < 10; bit++) {
            s.append((i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        return s.toString();
    }

    /** What n searches cost, for plates that are there or not. */
    private static String costs(GenericOpenHashTable<String, String> park, String[] plates) {
        long[] costs = new long[plates.length];
        for (int i = 0; i < plates.length; i++) {
            park.steps().reset();
            park.get(plates[i]);
            costs[i] = park.steps().probes();
        }
        return Costs.bestAverageWorst(costs) + " bays looked at";
    }

    /** Seven letters worked out from i, different for every i and with no pattern to them. */
    static String plate(int i) {
        long x = (i + 1) * 2_654_435_769L & 0xffffffffL;
        x ^= x >> 15;
        StringBuilder s = new StringBuilder();
        for (int letter = 0; letter < 7; letter++) {
            s.append((char) ('A' + x % 26));
            x /= 26;
        }
        return s.toString();
    }

    private static String[] plates(int from, int n) {
        String[] plates = new String[n];
        for (int i = 0; i < n; i++) {
            plates[i] = plate(from + i);
        }
        return plates;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("Where did I park?");
        out.add("  with cars left anywhere, finding one means walking past half of them on average");
        out.add("  here the plate decides the bay: its hash, divided by the number of bays, and the remainder");

        out.heading("The next bay along");
        GenericOpenHashTable<String, String> park = new GenericOpenHashTable<>();
        arrive(park, "KAB7", "Ann", out);
        arrive(park, "FOX1", "Ben", out);
        arrive(park, "RED4", "Cat", out);
        arrive(park, "SUN8", "Dan", out);
        out.add(bays(park));
        park.steps().reset();
        out.add("  get(SUN8) = " + park.get("SUN8") + ": " + park.steps().probes() + " bays looked at, from bay 4 onwards");
        park.steps().reset();
        out.add("  get(ZIP3) = " + park.get("ZIP3") + ": " + park.steps().probes() + " bay" + (park.steps().probes() == 1 ? "" : "s")
                + " looked at, because a car would not have driven past an empty one");

        out.heading("A car leaves");
        park.remove("RED4");
        out.add("  RED4 drives off from bay 4, where the search for SUN8 begins");
        out.add("  if bay 4 looked empty, that search would stop there and never reach SUN8 in bay 5");
        out.add("  so the bay is marked as left, and searches walk on past it");
        out.add(bays(park));
        out.add("  get(SUN8) = " + park.get("SUN8"));
        arrive(park, "OWL0", "Eve", out);
        out.add(bays(park));

        out.heading("Getting full");
        park.put("OWL2", "Fay");
        park.put("OWL3", "Gus");
        out.add("  with 6 of 8 bays taken, the free ones are hard to find");
        park.steps().reset();
        park.put("RED4", "Cat");
        out.add("  one more car, and there are " + park.capacity() + " bays: " + park.steps().moves() + " cars are parked again, and no markers are left");
        out.add(bays(park));

        out.heading("Any key with a hash code");
        GenericOpenHashTable<Permit, String> permits = new GenericOpenHashTable<>();
        permits.put(new Permit("Mill Lane", 12), "KAB7");
        permits.put(new Permit("Mill Lane", 14), "FOX1");
        out.add("  GenericOpenHashTable<Permit, String>: the car for Mill Lane 14 is " + permits.get(new Permit("Mill Lane", 14)));
        out.add("  equal records have equal hash codes, so a new Permit object finds the old one's entry");

        out.heading("Good days and bad days");
        GenericOpenHashTable<String, String> half = new GenericOpenHashTable<>();
        String[] some = plates(0, 1000);
        for (int i = 0; i < some.length; i++) {
            half.put(some[i], "someone");
        }
        out.add("  1,000 cars in " + Costs.number(half.capacity()) + " bays, finding one: " + costs(half, some));
        String[] more = plates(0, 1536);
        for (int i = 1000; i < more.length; i++) {
            half.put(more[i], "someone");
        }
        out.add("  1,536 cars in " + Costs.number(half.capacity()) + " bays, finding one: " + costs(half, more));
        out.add("  1,536 cars, looking for one that is not there: " + costs(half, plates(5000, 1000)));
        out.add("  cars grow into rows, and every car in a row slows the next: that is why it stops at 3 in 4");
        GenericOpenHashTable<String, String> alike = new GenericOpenHashTable<>();
        String[] numbered = new String[1000];
        for (int i = 0; i < numbered.length; i++) {
            numbered[i] = "car " + i;
            alike.put(numbered[i], "someone");
        }
        out.add("  1,000 plates that look alike, car 0 to car 999: " + costs(alike, numbered));
        out.add("  their hashes are neighbours, so they make long rows even when half the bays are free");
        GenericOpenHashTable<String, String> piled = new GenericOpenHashTable<>();
        String[] unlucky = new String[1024];
        for (int i = 0; i < unlucky.length; i++) {
            unlucky[i] = unluckyPlate(i);
            piled.put(unlucky[i], "someone");
        }
        out.add("  1,024 plates chosen to have one hash: " + costs(piled, unlucky));
        out.add("  get, put and remove: O(1) on average, O(n) at worst");
        out.add("  space: O(n), all of it in arrays, with no pointer for each entry");
        out.add("  already in Java: java.util.IdentityHashMap works this way; HashMap uses chains");
        return out.text();
    }
}
