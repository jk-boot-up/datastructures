package com.jk.explore.hyperloglog;

/**
 * Tells about how many different elements there were, from one small number in each of a few drawers.
 *
 * <p>The hash of an element is like a row of coin tosses. Its first bits pick a drawer. Then the zeros before the first
 * one are counted, and the drawer keeps the largest place of a first one that it has seen. Many zeros in a row are rare,
 * so a large number tells that many different elements have come. An element that comes again changes nothing.
 */
public final class HyperLogLog {

    private final byte[] drawers;
    private final int bits;                 // so many bits of the hash pick the drawer
    private final StepCounter steps = new StepCounter();

    /** @param bits from 4 to 16; there are 2 to the power of bits drawers */
    public HyperLogLog(int bits) {
        if (bits < 4 || bits > 16) {
            throw new IllegalArgumentException("4 to 16 bits, not " + bits);
        }
        this.bits = bits;
        drawers = new byte[1 << bits];
    }

    public int drawers() {
        return drawers.length;
    }

    public StepCounter steps() {
        return steps;
    }

    public int drawer(int number) {
        return drawers[number];
    }

    /** Notes an element. O(1). */
    public void add(String element) {
        int hash = mixedHash(element);
        int drawer = hash >>> 32 - bits;
        int rest = hash << bits;
        int place = 1;                      // the place of the first one behind the bits for the drawer
        while (place <= 32 - bits && rest >= 0) {
            rest <<= 1;                     // a number that is not negative begins with a zero
            place++;
        }
        steps.look();
        if (place > drawers[drawer]) {
            drawers[drawer] = (byte) place;
        }
    }

    /** About how many different elements there were. O(m) for m drawers. */
    public long estimate() {
        int m = drawers.length;
        int empty = 0;
        double sum = 0;
        for (byte place : drawers) {
            steps.look();
            sum += 1.0 / (1L << place);
            empty += place == 0 ? 1 : 0;
        }
        double alpha = m == 16 ? 0.673 : m == 32 ? 0.697 : m == 64 ? 0.709 : 0.7213 / (1 + 1.079 / m);
        double estimate = alpha * m * m / sum;
        if (estimate <= 2.5 * m && empty > 0) {
            estimate = 0;                   // only few elements: the empty drawers tell more
            for (int left = empty + 1; left <= m; left++) {
                estimate += (double) m / left;              // to fill one more when so many are empty takes about m / left
            }
        }
        return (long) (estimate + 0.5);
    }

    /** Takes over all that another one has seen: the larger number of each pair of drawers. O(m). */
    public void merge(HyperLogLog other) {
        if (other.bits != bits) {
            throw new IllegalArgumentException("both need the same number of drawers");
        }
        for (int i = 0; i < drawers.length; i++) {
            drawers[i] = (byte) Math.max(drawers[i], other.drawers[i]);
        }
    }

    /** The hash of an element, with all bits mixed well, so that each looks like the toss of a coin. */
    public int mixedHash(String element) {
        int h = hash(element);
        h = (h ^ h >>> 16) * 0x7feb352d;
        h = (h ^ h >>> 15) * 0x846ca68b;
        return h ^ h >>> 16;
    }

    private static int hash(String element) {
        int hash = 0;
        for (int i = 0; i < element.length(); i++) {
            hash = 31 * hash + element.charAt(i);
        }
        return hash;
    }
}
