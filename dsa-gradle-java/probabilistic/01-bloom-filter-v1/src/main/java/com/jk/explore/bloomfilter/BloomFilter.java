package com.jk.explore.bloomfilter;

/**
 * A row of bits that remembers which elements it has seen, without storing a single one of them.
 *
 * <p>Each element has a few places in the row, and they come from its hash. Adding it turns the bits there on. If one of
 * its bits is off, the element has certainly never been added. If all are on, it probably has been, but the bits may
 * also have been turned on by others.
 */
public final class BloomFilter {

    private final long[] words;             // the bits, 64 in each number
    private final int size;
    private final int hashes;
    private final StepCounter steps = new StepCounter();

    /** @param size how many bits there are; @param hashes how many places each element gets */
    public BloomFilter(int size, int hashes) {
        if (size < 1 || hashes < 1) {
            throw new IllegalArgumentException("a filter needs bits and places");
        }
        this.size = size;
        this.hashes = hashes;
        words = new long[(size + 63) / 64];
    }

    public int size() {
        return size;
    }

    public int hashes() {
        return hashes;
    }

    public StepCounter steps() {
        return steps;
    }

    public boolean isOn(int place) {
        return (words[place / 64] >>> place % 64 & 1) == 1;
    }

    /** Turns the bits of an element on. O(k) for k places. */
    public void add(String element) {
        int hash = hash(element);
        for (int i = 0; i < hashes; i++) {
            int place = place(hash, i);
            words[place / 64] |= 1L << place % 64;
        }
    }

    /** False: certainly never added. True: probably added. Best O(1), worst O(k) for k places. */
    public boolean mightContain(String element) {
        int hash = hash(element);
        for (int i = 0; i < hashes; i++) {
            steps.look();
            if (!isOn(place(hash, i))) {
                return false;
            }
        }
        return true;
    }

    /** One of the places of an element. */
    public int place(String element, int number) {
        return place(hash(element), number);
    }

    /** Mixes all bits of the hash well, and in another way for each number, so that each place looks like chance. */
    private int place(int hash, int number) {
        int h = hash + number * 0x9e3779b9;
        h = (h ^ h >>> 16) * 0x7feb352d;
        h = (h ^ h >>> 15) * 0x846ca68b;
        return Integer.remainderUnsigned(h ^ h >>> 16, size);
    }

    private static int hash(String element) {
        int hash = 0;
        for (int i = 0; i < element.length(); i++) {
            hash = 31 * hash + element.charAt(i);
        }
        return hash;
    }
}
