package com.jk.explore.hashtableseparatechainingrecursive;

/**
 * A hash table with separate chaining: an array of linked lists, and a sum that says which list a key is in.
 *
 * <p>The hash function turns a key into a number, and the remainder after dividing by the number of
 * buckets gives the bucket. Keys that land in the same bucket share a chain, which is searched one
 * node at a time. When there are more than 3 entries for every 4 buckets the table doubles, so the
 * chains stay short: O(1) on average. If every key landed in one bucket it would be one long list: O(n).
 *
 * <p>Chains are walked recursively: look at one node, then call the same method for the rest.
 */
public final class RecursiveChainedHashTable {

    private static final int INITIAL_CAPACITY = 8;

    private Node[] buckets = newBuckets(INITIAL_CAPACITY);
    private int size;
    private final StepCounter steps = new StepCounter();

    public int size() {
        return size;
    }

    /** The number of buckets. */
    public int capacity() {
        return buckets.length;
    }

    public StepCounter steps() {
        return steps;
    }

    /** The hash function: start at 0, then for each letter multiply by 31 and add the letter's code. */
    static int hash(String key) {
        int h = 0;
        for (int i = 0; i < key.length(); i++) {
            h = 31 * h + key.charAt(i);         // too big for an int? the extra bits are dropped
        }
        return h;
    }

    /** The bucket a key belongs in: the hash without its sign, modulo the number of buckets. */
    int bucketOf(String key) {
        return (hash(key) & 0x7fffffff) % buckets.length;
    }

    /** Search: the value for {@code key}, or null. Best and average O(1), worst O(n). */
    public String get(String key) {
        Node node = find(buckets[bucketOf(key)], key);
        return node == null ? null : node.value;
    }

    /** Insertion, or replacement when the key is there. Average O(1), worst O(n). @return the old value, or null */
    public String put(String key, String value) {
        Node node = find(buckets[bucketOf(key)], key);
        if (node != null) {
            String old = node.value;
            node.value = value;
            return old;
        }
        if (4 * (size + 1) > 3 * buckets.length) {
            grow();
        }
        int b = bucketOf(key);
        buckets[b] = new Node(key, value, buckets[b]);     // the new node goes first in its chain
        size++;
        return null;
    }

    /** Deletion. Average O(1), worst O(n). @return the value that was there, or null */
    public String remove(String key) {
        int b = bucketOf(key);
        Node node = find(buckets[b], key);
        if (node == null) {
            return null;
        }
        buckets[b] = without(buckets[b], node);
        size--;
        return node.value;
    }

    /** The number of nodes in the longest chain: the most comparisons any search can need. */
    public int longestChain() {
        int longest = 0;
        for (int b = 0; b < buckets.length; b++) {
            int n = 0;
            for (Node node = buckets[b]; node != null; node = node.next) {
                n++;
            }
            longest = n > longest ? n : longest;
        }
        return longest;
    }

    /** The keys in one bucket, in chain order. */
    public String chain(int bucket) {
        StringBuilder s = new StringBuilder();
        for (Node node = buckets[bucket]; node != null; node = node.next) {
            s.append(s.length() > 0 ? " -> " : "").append(node.key);
        }
        return s.toString();
    }

    private Node find(Node node, String key) {
        steps.enter();
        Node found;
        if (node == null) {
            found = null;                       // base case: the chain has ended
        } else {
            steps.compare();
            found = node.key.equals(key) ? node : find(node.next, key);
        }
        steps.exit();
        return found;
    }

    /** The chain with one node left out: every node before it is linked to the shortened rest. */
    private Node without(Node node, Node gone) {
        steps.enter();
        Node rest = node == gone ? node.next : node;
        if (node != gone) {
            node.next = without(node.next, gone);
        }
        steps.exit();
        return rest;
    }

    /** Doubles the number of buckets. Every key's bucket is worked out again, so every node may move. O(n). */
    private void grow() {
        Node[] old = buckets;
        buckets = newBuckets(2 * old.length);
        for (int b = 0; b < old.length; b++) {
            moveChain(old[b]);
        }
    }

    private void moveChain(Node node) {
        steps.enter();
        if (node != null) {
            Node next = node.next;
            move(node);
            moveChain(next);
        }
        steps.exit();
    }

    private void move(Node node) {
        int b = bucketOf(node.key);
        node.next = buckets[b];
        buckets[b] = node;
        steps.move();
    }

    private static Node[] newBuckets(int n) {
        return new Node[n];
    }
}
