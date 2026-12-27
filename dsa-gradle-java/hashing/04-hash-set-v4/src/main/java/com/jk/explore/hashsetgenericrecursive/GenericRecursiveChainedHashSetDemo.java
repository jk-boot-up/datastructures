package com.jk.explore.hashsetgenericrecursive;

/** Follows the guest list at a party door: in or not, no name twice, and two lists made into one. */
public final class GenericRecursiveChainedHashSetDemo {

    private GenericRecursiveChainedHashSetDemo() {
    }

    public static void main(String[] args) {
        System.out.print(run());
    }

    private static GenericRecursiveChainedHashSet<String> list(String... names) {
        GenericRecursiveChainedHashSet<String> list = new GenericRecursiveChainedHashSet<>();
        for (int i = 0; i < names.length; i++) {
            list.add(names[i]);
        }
        return list;
    }

    /** What asking for each of n names costs. */
    private static String costs(GenericRecursiveChainedHashSet<String> list, String[] names) {
        long[] costs = new long[names.length];
        for (int i = 0; i < names.length; i++) {
            list.steps().reset();
            list.contains(names[i]);
            costs[i] = list.steps().compares();
        }
        return Costs.bestAverageWorst(costs) + " comparisons";
    }

    /** One of 1,024 different names that all have the same hash: "Aa" and "BB" count the same. */
    static String unluckyName(int i) {
        StringBuilder s = new StringBuilder();
        for (int bit = 0; bit < 10; bit++) {
            s.append((i >> bit) % 2 == 0 ? "Aa" : "BB");
        }
        return s.toString();
    }

    /** Every line the demo prints, in order, each ending in a newline, so the tests can check them. */
    public static String run() {
        Lines out = new Lines();

        out.heading("A queue at the door");
        out.add("  1,000 names on paper, and each guest waits while the list is read: 500.5 names on average");
        out.add("  someone who is not invited waits longest, for all 1,000");

        out.heading("Is this name in?");
        GenericRecursiveChainedHashSet<String> family = list("Ann", "Ben", "Cat", "Dan");
        out.add("  the family's list: " + family);
        out.add("  the order comes from the hashes, not from who was written down first");
        family.steps().reset();
        out.add("  contains(Cat) = " + family.contains("Cat") + ": " + family.steps().compares() + " comparison" + (family.steps().compares() == 1 ? "" : "s"));
        family.steps().reset();
        out.add("  contains(Zoe) = " + family.contains("Zoe") + ": " + family.steps().compares() + " comparison" + (family.steps().compares() == 1 ? "" : "s"));

        out.heading("Never in twice");
        out.add("  add(Ann) = " + family.add("Ann") + ", because Ann is in already, and there are still " + family.size() + " names");
        out.add("  add(Eve) = " + family.add("Eve") + ", and now there are " + family.size());
        out.add("  remove(Dan) = " + family.remove("Dan") + ", and remove(Dan) again = " + family.remove("Dan"));

        out.heading("Two lists, one party");
        GenericRecursiveChainedHashSet<String> friends = list("Cat", "Eve", "Fay", "Gus");
        out.add("  family: " + family);
        out.add("  friends: " + friends);
        out.add("  union, for the invitations: " + family.union(friends) + ", with nobody invited twice");
        out.add("  intersection, on both lists: " + family.intersection(friends));

        out.heading("Any element with a hash code");
        GenericRecursiveChainedHashSet<Guest> guests = new GenericRecursiveChainedHashSet<>();
        guests.add(new Guest("Ann", "Mill Lane"));
        guests.add(new Guest("Ann", "High Street"));
        out.add("  GenericRecursiveChainedHashSet<Guest> holds " + guests.size() + " guests called Ann, from different streets");
        out.add("  contains(Ann from Mill Lane) = " + guests.contains(new Guest("Ann", "Mill Lane")) + ", though it is asked with a new Guest object");
        out.add("  with a class that has no equals and hashCode of its own, that answer would be false");

        out.heading("Good days and bad days");
        int n = 1000;
        String[] invited = new String[n];
        String[] strangers = new String[n];
        for (int i = 0; i < n; i++) {
            invited[i] = "guest " + i;
            strangers[i] = "stranger " + i;
        }
        String[] unlucky = new String[1024];
        for (int i = 0; i < unlucky.length; i++) {
            unlucky[i] = unluckyName(i);
        }
        GenericRecursiveChainedHashSet<String> fair = list(invited);
        GenericRecursiveChainedHashSet<String> piled = list(unlucky);
        out.add("  1,000 guests, asking for one who is in: " + costs(fair, invited));
        out.add("  1,000 guests, asking for one who is not: " + costs(fair, strangers));
        out.add("  1,024 names chosen to have one hash: " + costs(piled, unlucky));
        out.add("  contains, add and remove: O(1) on average, O(n) at worst; union and intersection: O(n + m) on average");
        piled.steps().reset();
        for (int i = 0; i < unlucky.length; i++) {
            piled.contains(unlucky[i]);
        }
        out.add("  call stack: one call for each node of a chain, up to " + Costs.number(piled.steps().maxDepth()) + " deep on the unlucky list");
        out.add("  space: O(n), one node for each name");
        out.add("  already in Java: java.util.HashSet, which is a HashMap that ignores its values");
        return out.text();
    }
}
