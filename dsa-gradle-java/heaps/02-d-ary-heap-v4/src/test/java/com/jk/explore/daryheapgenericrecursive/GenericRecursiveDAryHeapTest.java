package com.jk.explore.daryheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.PriorityQueue;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveDAryHeapTest {

    private static GenericRecursiveDAryHeap<Integer> of(int... values) {
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(3);
        for (int value : values) {
            heap.insert(value);
        }
        return heap;
    }

    /** Checks that nobody is smaller than the one above. */
    private static void check(GenericRecursiveDAryHeap<Integer> heap) {
        for (int i = 1; i < heap.size(); i++) {
            assertTrue(heap.at((i - 1) / heap.ways()) <= heap.at(i));
        }
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(3);
        assertEquals(0, heap.size());
        assertEquals("underflow: the heap is empty", assertThrows(IllegalStateException.class, heap::first).getMessage());
        assertThrows(IllegalStateException.class, heap::removeFirst);
        assertThrows(IndexOutOfBoundsException.class, () -> heap.at(0));
        assertEquals("", heap.toString());
    }

    @Test
    void theSmallestIsAlwaysAtTheFront() {
        GenericRecursiveDAryHeap<Integer> heap = of(5);
        assertEquals(5, heap.first());
        heap.insert(7);
        assertEquals(5, heap.first());
        heap.insert(2);
        assertEquals(2, heap.first());
        assertEquals("2 / 7 5", heap.toString());
        assertThrows(IllegalArgumentException.class, () -> new GenericRecursiveDAryHeap<>(1));
    }

    @Test
    void theSameValueMayBeInTwice() {
        GenericRecursiveDAryHeap<Integer> heap = of(3, 1, 3, 1);
        assertEquals(1, heap.removeFirst());
        assertEquals(1, heap.removeFirst());
        assertEquals(3, heap.removeFirst());
        assertEquals(3, heap.removeFirst());
        assertEquals(0, heap.size());
    }

    @Test
    void theLastOneSinksBelowTheSmallestOfAll() {
        GenericRecursiveDAryHeap<Integer> heap = of(1, 5, 4, 2, 9, 8, 7, 6);
        assertEquals("1 / 5 4 2 / 9 8 7 6", heap.toString());
        assertEquals(1, heap.removeFirst());
        assertEquals("2 / 5 4 6 / 9 8 7", heap.toString());
    }

    @Test
    void allAtOnceGivesAHeapOfAnyLength() {
        Random random = new Random(5);
        for (int n = 0; n < 60; n++) {
            int ways = 2 + n % 7;
            Integer[] values = new Integer[n];
            for (int i = 0; i < n; i++) {
                values[i] = random.nextInt(40);
            }
            Integer[] sorted = values.clone();
            Arrays.sort(sorted);
            GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(ways, values);
            check(heap);
            assertEquals(n, heap.size());
            assertTrue(heap.steps().moves() <= n);
            for (int expected : sorted) {
                assertEquals(expected, heap.removeFirst());
            }
        }
    }

    @Test
    void noWayIsLongerThanTheTreeIsHigh() {
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(3);
        for (int i = 100_000; i > 0; i--) {
            heap.steps().reset();
            heap.insert(i);
            assertTrue(heap.steps().moves() <= 11);
        }
        for (int i = 1; i <= 100_000; i++) {
            heap.steps().reset();
            assertEquals(i, heap.removeFirst());
            assertTrue(heap.steps().moves() <= 11);
        }
    }

    @Test
    void itBehavesLikeAPriorityQueueOnRandomWork() {
        Random random = new Random(74);
        PriorityQueue<Integer> expected = new PriorityQueue<>();
        GenericRecursiveDAryHeap<Integer> heap = new GenericRecursiveDAryHeap<>(4);
        for (int i = 0; i < 20_000; i++) {
            if (random.nextInt(5) < 3 || expected.isEmpty()) {
                int value = random.nextInt(500);
                expected.add(value);
                heap.insert(value);
            } else {
                assertEquals(expected.remove(), heap.removeFirst());
            }
            assertEquals(expected.size(), heap.size());
            assertEquals(expected.peek(), heap.size() == 0 ? null : heap.first());
            if (i % 50 == 0) {
                check(heap);
            }
        }
    }
}
