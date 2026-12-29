package com.jk.explore.bitset;

/**
 * A set of whole numbers from 0 up to a fixed size: one bit for each number, on when it is in the set.
 *
 * <p>The bits are packed into numbers of 64 bits. So one step of the computer can work on 64 of them at once.
 */
public final class BitSet {

    private final long[] words;
    private final int size;
    private final StepCounter steps = new StepCounter();

    public BitSet(int size) {
        if (size < 0) {
            throw new IllegalArgumentException("a size cannot be " + size);
        }
        this.size = size;
        words = new long[(size + 63) / 64];
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /** O(1): number 70 is bit 6 of the second word, for 70 is 64 and 6. */
    public boolean contains(int number) {
        check(number);
        steps.look();
        return (words[number / 64] >>> number % 64 & 1) == 1;
    }

    /** Turns the bit on. O(1). */
    public void add(int number) {
        check(number);
        steps.look();
        words[number / 64] |= 1L << number % 64;
    }

    /** Turns the bit off. O(1). */
    public void remove(int number) {
        check(number);
        steps.look();
        words[number / 64] &= ~(1L << number % 64);
    }

    /** How many bits are on. O(n / 64 + k) for k bits that are on. */
    public int count() {
        int count = 0;
        for (long word : words) {
            steps.look();
            for (; word != 0; word &= word - 1) {       // turns the last bit that is on off
                count++;
            }
        }
        return count;
    }

    /** The first number from here on that is not in the set, or -1. O(n / 64) at worst: a full word is one step. */
    public int nextFree(int from) {
        for (int w = from / 64; w < words.length; w++) {
            long free = free(w);
            if (w == from / 64) {
                free &= -1L << from % 64;               // leave out what comes before
            }
            if (free != 0) {
                return 64 * w + lowest(free);
            }
        }
        return -1;
    }

    /** The first number that is not in the set, and neither is the next one; or -1. O(n / 64) at worst. */
    public int firstFreePair() {
        for (int w = 0; w < words.length; w++) {
            long free = free(w);
            long next = free >>> 1;                     // everybody looks at the neighbour
            if (w + 1 < words.length) {
                next |= free(w + 1) << 63;
            }
            if ((free & next) != 0) {
                return 64 * w + lowest(free & next);
            }
        }
        return -1;
    }

    /** Adds all numbers of another set of the same size. O(n / 64). */
    public void addAll(BitSet other) {
        checkSize(other);
        for (int w = 0; w < words.length; w++) {
            steps.look();
            words[w] |= other.words[w];
        }
    }

    /** Keeps only the numbers that are in both sets. O(n / 64). */
    public void keepCommon(BitSet other) {
        checkSize(other);
        for (int w = 0; w < words.length; w++) {
            steps.look();
            words[w] &= other.words[w];
        }
    }

    /** The bits of a word turned around, and off behind the end of the set. */
    private long free(int w) {
        steps.look();
        long free = ~words[w];
        return w == size / 64 ? free & (1L << size % 64) - 1 : free;
    }

    private static int lowest(long word) {
        int place = 0;
        while ((word >>> place & 1) == 0) {
            place++;
        }
        return place;
    }

    private void check(int number) {
        if (number < 0 || number >= size) {
            throw new IndexOutOfBoundsException(number + " of " + size);
        }
    }

    private void checkSize(BitSet other) {
        if (other.size != size) {
            throw new IllegalArgumentException("the sets need the same size");
        }
    }
}
