package com.jk.explore.segmenttreerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;

import org.junit.jupiter.api.Test;

class RecursiveSegmentTreeTest {

    @Test
    void oneValueIsItsOwnTree() {
        RecursiveSegmentTree tree = new RecursiveSegmentTree(new int[] {7});
        assertEquals(7, tree.sum(0, 0));
        assertEquals(7, tree.largest(0, 0));
        tree.set(0, -2);
        assertEquals(-2, tree.sum(0, 0));
        assertEquals(-2, tree.largest(0, 0));
    }

    @Test
    void wrongPlacesAreRefused() {
        RecursiveSegmentTree tree = new RecursiveSegmentTree(new int[] {1, 2, 3});
        assertThrows(IndexOutOfBoundsException.class, () -> tree.sum(-1, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.sum(0, 3));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.largest(2, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.set(3, 1));
        assertThrows(IllegalArgumentException.class, () -> new RecursiveSegmentTree(new int[0]));
    }

    @Test
    void sumsMayBeLargerThanAnInt() {
        RecursiveSegmentTree tree = new RecursiveSegmentTree(new int[] {Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE});
        assertEquals(3L * Integer.MAX_VALUE, tree.sum(0, 2));
    }

    @Test
    void theValuesGivenAreCopied() {
        int[] values = {1, 2};
        RecursiveSegmentTree tree = new RecursiveSegmentTree(values);
        values[0] = 100;
        assertEquals(3, tree.sum(0, 1));
    }

    @Test
    void itAgreesWithAPlainArrayOnRandomWork() {
        Random random = new Random(103);
        for (int size = 1; size <= 40; size++) {
            int[] values = new int[size];
            for (int i = 0; i < size; i++) {
                values[i] = random.nextInt(201) - 100;
            }
            RecursiveSegmentTree tree = new RecursiveSegmentTree(values);
            for (int round = 0; round < 200; round++) {
                int i = random.nextInt(size);
                values[i] = random.nextInt(201) - 100;
                tree.set(i, values[i]);
                int from = random.nextInt(size);
                int to = from + random.nextInt(size - from);
                long sum = 0;
                int largest = Integer.MIN_VALUE;
                for (int j = from; j <= to; j++) {
                    sum += values[j];
                    largest = Math.max(largest, values[j]);
                }
                assertEquals(sum, tree.sum(from, to));
                assertEquals(largest, tree.largest(from, to));
            }
        }
    }
}
