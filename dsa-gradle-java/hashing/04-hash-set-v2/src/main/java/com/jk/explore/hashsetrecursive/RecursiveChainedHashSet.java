package com.jk.explore.hashsetrecursive;

/**
 * A hash set: a hash table that keeps only keys, so it answers one question, "is it in?", in O(1) on average.
 *
 * <p>An element's hash gives its bucket, and elements in the same bucket are chained. Adding looks
 * along the chain first, which is why an element is never in the set twice. The buckets are doubled
 * when there are more than 3 elements for every 4 of them, so the chains stay short.
 *
 * <p>Chains are walked recursively: look at one node, then call the same method for the rest.
 */
public final class RecursiveChainedHashSet {

    private Node[] buckets = newBuckets(8);
    private int size;
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The hash function: start at 0, then for each letter multiply by 31 and add the letter's code. */
    static int hash(String element) {
        int h = 0;
        for (int i = 0; i < element.length(); i++) {
            h = 31 * h + element.charAt(i);
        }
        return h;
    }

    private int bucketOf(String element) {
        return (hash(element) & 0x7fffffff) % buckets.length;
    }

    /** Is the element in the set? Best and average O(1), worst O(n). */
    public boolean contains(String element) {
        return contains(buckets[bucketOf(element)], element);
    }

    /** Puts the element in. Average O(1), worst O(n). @return false when it was in already, and nothing changed */
    public boolean add(String element) {
        if (contains(element)) {
            return false;
        }
        if (4 * (size + 1) > 3 * buckets.length) {
            grow();
        }
        int b = bucketOf(element);
        buckets[b] = new Node(element, buckets[b]);
        size++;
        return true;
    }

    /** Takes the element out. Average O(1), worst O(n). @return false when it was not in */
    public boolean remove(String element) {
        int b = bucketOf(element);
        int before = size;
        buckets[b] = without(buckets[b], element);
        return size < before;
    }

    /** Union: everything that is in this set, the other, or both. O(n + m) on average. */
    public RecursiveChainedHashSet union(RecursiveChainedHashSet other) {
        RecursiveChainedHashSet both = new RecursiveChainedHashSet();
        for (int b = 0; b < buckets.length; b++) {
            both.addChain(buckets[b], null);
        }
        for (int b = 0; b < other.buckets.length; b++) {
            both.addChain(other.buckets[b], null);
        }
        return both;
    }

    /** Intersection: only what is in both. O(n) on average: one look in the other set for each element here. */
    public RecursiveChainedHashSet intersection(RecursiveChainedHashSet other) {
        RecursiveChainedHashSet common = new RecursiveChainedHashSet();
        for (int b = 0; b < buckets.length; b++) {
            common.addChain(buckets[b], other);
        }
        return common;
    }

    /** Every element, bucket by bucket: a set has no order of its own. */
    @Override
    public String toString() {
        StringBuilder s = new StringBuilder("{");
        for (int b = 0; b < buckets.length; b++) {
            for (Node node = buckets[b]; node != null; node = node.next) {
                s.append(s.length() > 1 ? ", " : "").append(node.element);
            }
        }
        return s.append('}').toString();
    }

    /** Adds the elements of a chain, or only those that are also in {@code filter} when there is one. */
    private void addChain(Node node, RecursiveChainedHashSet filter) {
        steps.enter();
        if (node != null) {
            if (filter == null || filter.contains(node.element)) {
                add(node.element);
            }
            addChain(node.next, filter);
        }
        steps.exit();
    }

    private boolean contains(Node node, String element) {
        steps.enter();
        boolean found = false;                  // base case: the chain has ended
        if (node != null) {
            steps.compare();
            found = node.element.equals(element) || contains(node.next, element);
        }
        steps.exit();
        return found;
    }

    /** The chain without the element: every node before it is linked to the shortened rest. */
    private Node without(Node node, String element) {
        steps.enter();
        Node rest = node;
        if (node != null) {
            steps.compare();
            if (node.element.equals(element)) {
                rest = node.next;
                size--;
            } else {
                node.next = without(node.next, element);
            }
        }
        steps.exit();
        return rest;
    }

    /** Doubles the buckets and puts every node in the bucket it now belongs in. O(n). */
    private void grow() {
        Node[] old = buckets;
        buckets = newBuckets(2 * old.length);
        for (int b = 0; b < old.length; b++) {
            Node node = old[b];
            while (node != null) {
                Node next = node.next;
                int to = bucketOf(node.element);
                node.next = buckets[to];
                buckets[to] = node;
                node = next;
            }
        }
    }

    private static Node[] newBuckets(int n) {
        return new Node[n];
    }
}
