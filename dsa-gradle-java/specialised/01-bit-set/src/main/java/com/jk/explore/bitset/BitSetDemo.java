package com.jk.explore.bitset;

/** Follows the ticket office of a cinema. */
public final class BitSetDemo {

    private BitSetDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static String row(BitSet booked) {
        StringBuilder out = new StringBuilder();
        for (int seat = 0; seat < booked.size(); seat++) {
            out.append(booked.contains(seat) ? '1' : '0');
        }
        return out.toString();
    }

    private static BitSet booked(int size, int... seats) {
        BitSet row = new BitSet(size);
        for (int seat : seats) {
            row.add(seat);
        }
        return row;
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A row in a cinema");
        out.add("  a row has 16 seats, from 0 to 15, and each is booked or free: that is one bit for each seat");
        BitSet afternoon = new BitSet(16);
        out.add("  " + row(afternoon) + "  nobody has booked yet, and all 16 seats are in one number");

        out.heading("Booking a seat");
        afternoon.add(3);
        out.add("  " + row(afternoon) + "  seat 3 is booked: turn bit 3 on");
        afternoon = booked(16, 3, 0, 2, 4, 5, 8);
        out.add("  " + row(afternoon) + "  and then the seats 0, 2, 4, 5 and 8");
        out.add("  is seat 4 taken? " + (afternoon.contains(4) ? "yes" : "no") + "; and seat 7? " + (afternoon.contains(7) ? "yes" : "no"));

        out.heading("Two seats side by side");
        out.add("  the first free seat is " + afternoon.nextFree(0) + ", but Ann and Ben want to sit together");
        out.add("  " + turned(afternoon, 0) + "  turn all bits around: 1 is free now");
        out.add("  " + turned(afternoon, 1) + "  and move them one place to the left, so that each seat sees its neighbour");
        out.add("  where both have a 1, two seats are free: the first ones are " + afternoon.firstFreePair() + " and " + (afternoon.firstFreePair() + 1));

        out.heading("The same seat twice");
        BitSet evening = booked(16, 1, 6, 7);
        out.add("  Cat comes in the afternoon and in the evening, and wants the same seat");
        out.add("  " + row(afternoon) + "  the afternoon");
        out.add("  " + row(evening) + "  the evening");
        evening.addAll(afternoon);
        out.add("  " + row(evening) + "  booked in one of them, or in both; that is one single step for all seats");
        out.add("  the first seat that is free both times is " + evening.nextFree(0));

        out.heading("How many are booked?");
        out.add("  turn off the last bit that is on, again and again, until none is left: " + afternoon.count() + " times, so " + afternoon.count() + " seats");

        out.heading("Good days and bad days");
        int n = 1_000_000;
        BitSet hall = new BitSet(n);
        for (int seat = 0; seat < n; seat++) {
            if (seat % 10_000 != 9999) {
                hall.add(seat);
            }
        }
        BitSet other = new BitSet(n);
        hall.steps().reset();
        hall.addAll(other);
        out.add("  a million seats take 125,000 bytes, and with one byte for each it would be a million");
        out.add("  to put two such sets together takes " + Costs.number(hall.steps().looks()) + " steps, for each does 64 seats at once");
        int[] order = Mixed.order(1000);
        long[] costs = new long[1000];
        for (int i = 0; i < 1000; i++) {
            hall.steps().reset();
            hall.nextFree(1000 * order[i]);
            costs[i] = hall.steps().looks();
        }
        out.add("  only each 10,000th seat is free; the next free one is found after: " + Costs.bestAverageWorst(costs) + " looks");
        out.add("  contains, add and remove: always O(1)");
        out.add("  nextFree: best O(1), worst O(n / 64); addAll and keepCommon: always O(n / 64)");
        out.add("  space: O(n), one bit for each number that could be in the set, whether it is or not");
        out.add("  so it is a bad choice for a few very large numbers");
        out.add("  already in Java: java.util.BitSet");
        return out.text();
    }

    /** The seats turned around, 1 for free, and moved to the left by some places. */
    private static String turned(BitSet booked, int moved) {
        StringBuilder out = new StringBuilder();
        for (int seat = moved; seat < booked.size() + moved; seat++) {
            out.append(seat < booked.size() && !booked.contains(seat) ? '1' : '0');
        }
        return out.toString();
    }
}
