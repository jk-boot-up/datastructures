package com.jk.explore.hyperloglog;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

class HyperLogLogTest {

    private static HyperLogLog seen(int bits, int from, int to) {
        HyperLogLog counter = new HyperLogLog(bits);
        for (int i = from; i < to; i++) {
            counter.add("x" + i);
        }
        return counter;
    }

    private static void assertNear(long expected, long actual, double part) {
        assertTrue(Math.abs(actual - expected) <= expected * part, expected + " expected, " + actual + " estimated");
    }

    @Test
    void nobodyWasThere() {
        assertEquals(0, new HyperLogLog(4).estimate());
        assertEquals(0, new HyperLogLog(16).estimate());
    }

    @Test
    void aFewAreCountedNearlyExactly() {
        for (int n = 1; n <= 50; n++) {
            assertNear(n, seen(14, 0, n).estimate(), 0.05);
        }
    }

    @Test
    void comingAgainChangesNothing() {
        HyperLogLog counter = seen(10, 0, 5000);
        long before = counter.estimate();
        for (int i = 0; i < 20_000; i++) {
            counter.add("x" + i % 5000);
        }
        assertEquals(before, counter.estimate());
    }

    @Test
    void manyAreCountedWithASmallMistake() {
        assertNear(1000, seen(12, 0, 1000).estimate(), 0.07);
        assertNear(10_000, seen(12, 0, 10_000).estimate(), 0.07);
        assertNear(300_000, seen(12, 0, 300_000).estimate(), 0.07);
        assertNear(300_000, seen(14, 0, 300_000).estimate(), 0.04);
    }

    @Test
    void twoCanBeMerged() {
        HyperLogLog one = seen(10, 0, 30_000);
        one.merge(seen(10, 20_000, 50_000));
        HyperLogLog both = seen(10, 0, 50_000);
        assertEquals(both.estimate(), one.estimate());
        for (int i = 0; i < 1024; i++) {
            assertEquals(both.drawer(i), one.drawer(i));
        }
        assertThrows(IllegalArgumentException.class, () -> one.merge(new HyperLogLog(11)));
        assertThrows(IllegalArgumentException.class, () -> new HyperLogLog(3));
        assertThrows(IllegalArgumentException.class, () -> new HyperLogLog(17));
    }
}
