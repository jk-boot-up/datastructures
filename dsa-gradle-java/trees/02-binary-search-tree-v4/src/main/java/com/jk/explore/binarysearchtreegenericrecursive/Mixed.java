package com.jk.explore.binarysearchtreegenericrecursive;

/** Puts numbers in a mixed order, and in the same mixed order every time, so the demo's numbers never change. */
final class Mixed {

    private Mixed() {
    }

    /** The numbers 0 to n - 1, shuffled: from the last place down, each is swapped with one before it. */
    static int[] order(int n) {
        int[] a = new int[n];
        for (int i = 0; i < n; i++) {
            a[i] = i;
        }
        int state = 2026;
        for (int i = n - 1; i > 0; i--) {
            state ^= state << 13;       // xorshift: a small generator of random-looking numbers
            state ^= state >>> 17;
            state ^= state << 5;
            int j = (state >>> 1) % (i + 1);
            int t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
        return a;
    }
}
