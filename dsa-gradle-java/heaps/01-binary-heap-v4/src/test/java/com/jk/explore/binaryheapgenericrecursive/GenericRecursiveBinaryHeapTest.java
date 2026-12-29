package com.jk.explore.binaryheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.PriorityQueue;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveBinaryHeapTest {

    private static GenericRecursiveBinaryHeap<Integer> of(int... values) {
        GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>();
        for (int value : values) {
            heap.insert(value);
        }
        return heap;
    }

    /** Checks that nobody is smaller than the one above. */
    private static void check(GenericRecursiveBinaryHeap<Integer> heap) {
        for (int i = 1; i < heap.size(); i++) {
            assertTrue(heap.at((i - 1) / 2) <= heap.at(i));
        }
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>();
        assertEquals(0, heap.size());
        assertEquals("underflow: the heap is empty", assertThrows(IllegalStateException.class, heap::first).getMessage());
        assertThrows(IllegalStateException.class, heap::removeFirst);
        assertThrows(IndexOutOfBoundsException.class, () -> heap.at(0));
        assertEquals("", heap.toString());
    }

    @Test
    void theSmallestIsAlwaysAtTheFront() {
        GenericRecursiveBinaryHeap<Integer> heap = of(5);
        assertEquals(5, heap.first());
        heap.insert(7);
        assertEquals(5, heap.first());
        heap.insert(2);
        assertEquals(2, heap.first());
        assertEquals("2 / 7 5", heap.toString());
    }

    @Test
    void theSameValueMayBeInTwice() {
        GenericRecursiveBinaryHeap<Integer> heap = of(3, 1, 3, 1);
        assertEquals(1, heap.removeFirst());
        assertEquals(1, heap.removeFirst());
        assertEquals(3, heap.removeFirst());
        assertEquals(3, heap.removeFirst());
        assertEquals(0, heap.size());
    }

    @Test
    void theLastOneSinksBelowTheSmallerOfTheTwo() {
        GenericRecursiveBinaryHeap<Integer> heap = of(1, 4, 3, 6, 5, 8, 7);
        assertEquals(1, heap.removeFirst());
        assertEquals("3 / 4 7 / 6 5 8", heap.toString());
    }

    @Test
    void allAtOnceGivesAHeapOfAnyLength() {
        Random random = new Random(5);
        for (int n = 0; n < 60; n++) {
            Integer[] values = new Integer[n];
            for (int i = 0; i < n; i++) {
                values[i] = random.nextInt(40);
            }
            Integer[] sorted = values.clone();
            Arrays.sort(sorted);
            GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>(values);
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
        GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>();
        for (int i = 100_000; i > 0; i--) {
            heap.steps().reset();
            heap.insert(i);
            assertTrue(heap.steps().moves() <= 16);
        }
        for (int i = 1; i <= 100_000; i++) {
            heap.steps().reset();
            assertEquals(i, heap.removeFirst());
            assertTrue(heap.steps().moves() <= 16);
        }
    }

    @Test
    void itBehavesLikeAPriorityQueueOnRandomWork() {
        Random random = new Random(74);
        PriorityQueue<Integer> expected = new PriorityQueue<>();
        GenericRecursiveBinaryHeap<Integer> heap = new GenericRecursiveBinaryHeap<>();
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
