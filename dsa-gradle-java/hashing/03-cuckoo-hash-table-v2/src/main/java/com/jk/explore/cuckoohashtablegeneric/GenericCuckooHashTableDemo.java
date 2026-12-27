package com.jk.explore.cuckoohashtablegeneric;

/** Follows a cloakroom where every guest's coat has two possible lockers, so it is found in two looks. */
public final class GenericCuckooHashTableDemo {

    private GenericCuckooHashTableDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static Coat coat(String colour) {
        return new Coat(colour, 1);
    }

    private static void show(GenericCuckooHashTable<String, Coat> room, Lines out) {
        for (int row = 0; row < 2; row++) {
            StringBuilder s = new StringBuilder(row == 0 ? "    row A:" : "    row B:");
            for (int i = 0; i < room.capacity(); i++) {
                s.append(' ').append(room.keyAt(row, i) == null ? "-" : room.keyAt(row, i));
            }
            out.add(s.toString());
        }
    }

    private static void lockers(GenericCuckooHashTable<String, Coat> room, String guest, Lines out) {
        out.add("  " + guest + " has locker A" + room.slotOf(0, guest) + " or B" + room.slotOf(1, guest));
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A quick table with slow days");
        out.add("  in an ordinary hash table, unlucky keys pile up, and one search may walk past them all");
        out.add("  this cloakroom promises more: any coat is in one of two lockers, so two looks always settle it");

        out.heading("Two lockers for every guest");
        GenericCuckooHashTable<String, Coat> room = new GenericCuckooHashTable<>();
        lockers(room, "Ann", out);
        lockers(room, "Cat", out);
        room.put("Ann", coat("red"));
        room.put("Cat", coat("blue"));
        out.add("  both row A lockers are free, so the coats go in:");
        show(room, out);

        out.heading("Pushed out, like an egg from a nest");
        lockers(room, "Dan", out);
        room.steps().reset();
        room.put("Dan", coat("grey"));
        out.add("  Dan's coat takes A1, and Ann's moves to its other locker: " + room.steps().moves() + " move");
        show(room, out);
        lockers(room, "Leo", out);
        room.steps().reset();
        room.put("Leo", coat("green"));
        out.add("  Leo's takes A6, Cat's moves to B2, Ann's back to A1, and Dan's to B0: " + room.steps().moves() + " moves");
        show(room, out);
        room.steps().reset();
        out.add("  get(Dan) = " + room.get("Dan") + ": " + room.steps().looks() + " looks, and never more");

        out.heading("Three coats, two lockers");
        lockers(room, "Ida", out);
        out.add("  so have Leo and Cat: the three would push each other round for ever");
        room.put("Ida", coat("white"));
        out.add("  after 32 moves the cloakroom gives up and doubles its rows, and then once more, to " + room.capacity() + " lockers:");
        show(room, out);
        out.add("  with more lockers the three have different ones, and " + room.size() + " coats hang safely");
        out.add("  remove(Cat) = " + room.remove("Cat") + ", and get(Cat) = " + room.get("Cat"));
        GenericCuckooHashTable<String, Coat> odd = new GenericCuckooHashTable<>();
        odd.put("AaAa", coat("red"));
        odd.put("AaBB", coat("red"));
        try {
            odd.put("BBBB", coat("red"));
            throw new AssertionError("three keys shared two slots");
        } catch (IllegalStateException e) {
            out.add("  but no number of lockers can part three names with one hash: " + e.getMessage());
        }

        out.heading("Any key with a hash code");
        GenericCuckooHashTable<Integer, String> tickets = new GenericCuckooHashTable<>();
        for (int ticket = 100; ticket < 110; ticket++) {
            tickets.put(ticket, "locker for " + ticket);
        }
        out.add("  GenericCuckooHashTable<Integer, String>, by ticket number: " + tickets.get(107));
        out.add("  both slots are worked out from the one hashCode, so a key type needs nothing extra");

        out.heading("Good days and bad days");
        int n = 1000;
        GenericCuckooHashTable<String, Coat> big = new GenericCuckooHashTable<>();
        long[] moves = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.put("guest " + i, coat("black"));
            moves[i] = big.steps().moves();
        }
        long[] looks = new long[n];
        for (int i = 0; i < n; i++) {
            big.steps().reset();
            big.get("guest " + i);
            looks[i] = big.steps().looks();
        }
        out.add("  get among 1,000: " + Costs.bestAverageWorst(looks) + " looks");
        out.add("  put, 1,000 times: " + Costs.bestAverageWorst(moves) + " moves, the worst when the rows had to grow");
        out.add("  get and remove: O(1) even in the worst case; put: O(1) on average, O(n) at worst");
        out.add("  space: O(n), with " + Costs.number(2L * big.capacity()) + " lockers for 1,000 coats: more than half must stay empty, or the moves never end");
        out.add("  already in Java: nothing; HashMap uses chains");
        return out.text();
    }
}
