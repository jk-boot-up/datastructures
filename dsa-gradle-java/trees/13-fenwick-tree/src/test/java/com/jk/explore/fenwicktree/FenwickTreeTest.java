package com.jk.explore.fenwicktree;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;

import org.junit.jupiter.api.Test;

class FenwickTreeTest {

    @Test
    void aTreeWithoutDaysHasTheTotalZero() {
        FenwickTree tree = new FenwickTree(0);
        assertEquals(0, tree.total(0));
        assertEquals(1, tree.dayOfReaching(5));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.add(1, 1));
        assertThrows(IllegalArgumentException.class, () -> new FenwickTree(-1));
    }

    @Test
    void wrongDaysAreRefused() {
        FenwickTree tree = new FenwickTree(3);
        assertThrows(IndexOutOfBoundsException.class, () -> tree.add(0, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.add(4, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.total(4));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.total(-1));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.sum(0, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.sum(3, 2));
    }

    @Test
    void anEntryCoversAPowerOfTwo() {
        assertEquals(1, FenwickTree.covers(7));
        assertEquals(2, FenwickTree.covers(6));
        assertEquals(4, FenwickTree.covers(12));
        assertEquals(8, FenwickTree.covers(8));
    }

    @Test
    void theGoalIsReachedOnTheFirstDayThatIsFarEnough() {
        FenwickTree tree = new FenwickTree(5);
        tree.add(2, 10);
        tree.add(4, 5);
        assertEquals(1, tree.dayOfReaching(0));
        assertEquals(2, tree.dayOfReaching(1));
        assertEquals(2, tree.dayOfReaching(10));
        assertEquals(4, tree.dayOfReaching(11));
        assertEquals(6, tree.dayOfReaching(16));
    }

    @Test
    void itAgreesWithAPlainArrayOnRandomWork() {
        Random random = new Random(107);
        for (int size = 1; size <= 40; size++) {
            long[] days = new long[size + 1];
            FenwickTree tree = new FenwickTree(size);
            for (int round = 0; round < 200; round++) {
                int day = 1 + random.nextInt(size);
                long amount = random.nextInt(100) - Math.min(50, days[day]);
                days[day] += amount;
                tree.add(day, amount);
                int from = 1 + random.nextInt(size);
                int to = from + random.nextInt(size - from + 1);
                long sum = 0;
                for (int i = from; i <= to; i++) {
                    sum += days[i];
                }
                assertEquals(sum, tree.sum(from, to));
                long goal = 1 + random.nextInt(2000);
                int reached = 0;
                for (long total = 0; reached <= size && total < goal; ) {
                    reached++;
                    total += reached <= size ? days[reached] : 0;
                }
                assertEquals(reached, tree.dayOfReaching(goal));
            }
        }
    }
}
