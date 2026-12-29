package com.jk.explore.pairingheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.List;
import java.util.PriorityQueue;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursivePairingHeapTest {

    /** Checks that nothing is smaller than the one above it, and that no node is missing. */
    private static void check(GenericRecursivePairingHeap<Integer> heap) {
        ArrayDeque<Node<Integer>> open = new ArrayDeque<>();
        if (heap.root() != null) {
            assertNull(heap.root().next());
            open.add(heap.root());
        }
        int nodes = 0;
        while (!open.isEmpty()) {
            Node<Integer> node = open.remove();
            nodes++;
            for (Node<Integer> below = node.below(); below != null; below = below.next()) {
                assertTrue(below.value() >= node.value());
                open.add(below);
            }
        }
        assertEquals(heap.size(), nodes);
    }

    private static void takesOut(GenericRecursivePairingHeap<Integer> heap, int... expected) {
        for (int value : expected) {
            assertEquals(value, heap.first());
            assertEquals(value, heap.removeFirst());
            check(heap);
        }
    }

    private static GenericRecursivePairingHeap<Integer> of(int... values) {
        GenericRecursivePairingHeap<Integer> heap = new GenericRecursivePairingHeap<>();
        for (int value : values) {
            heap.insert(value);
        }
        check(heap);
        return heap;
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        GenericRecursivePairingHeap<Integer> heap = new GenericRecursivePairingHeap<>();
        assertEquals("underflow: the heap is empty", assertThrows(IllegalStateException.class, heap::first).getMessage());
        assertThrows(IllegalStateException.class, heap::removeFirst);
        assertEquals(0, heap.size());
    }

    @Test
    void theSmallestComesOutFirstAndEqualOnesBoth() {
        takesOut(of(5, 3, 8, 3, 1, 9, 1), 1, 1, 3, 3, 5, 8, 9);
    }

    @Test
    void mergingTakesEverythingAndLeavesTheOtherEmpty() {
        GenericRecursivePairingHeap<Integer> heap = of(4, 1, 7);
        GenericRecursivePairingHeap<Integer> other = of(5, 2);
        heap.merge(other);
        assertEquals(5, heap.size());
        assertEquals(0, other.size());
        assertThrows(IllegalStateException.class, other::first);
        other.insert(6);
        takesOut(heap, 1, 2, 4, 5, 7);
        takesOut(other, 6);
    }

    @Test
    void mergingWithAnEmptyHeapOrWithItselfChangesNothing() {
        GenericRecursivePairingHeap<Integer> heap = of(4, 1, 7);
        heap.merge(new GenericRecursivePairingHeap<>());
        heap.merge(heap);
        assertEquals(3, heap.size());
        GenericRecursivePairingHeap<Integer> empty = new GenericRecursivePairingHeap<>();
        empty.merge(heap);
        takesOut(empty, 1, 4, 7);
    }

    @Test
    void manyComeOutInOrderHoweverTheyCameIn() {
        int n = 5000;
        GenericRecursivePairingHeap<Integer> rising = new GenericRecursivePairingHeap<>();
        GenericRecursivePairingHeap<Integer> falling = new GenericRecursivePairingHeap<>();
        for (int i = 0; i < n; i++) {
            rising.insert(i);
            falling.insert(n - 1 - i);
        }
        for (int i = 0; i < n; i++) {
            assertEquals(i, rising.removeFirst());
            assertEquals(i, falling.removeFirst());
        }
    }

    @Test
    void twoHeapsAgreeWithPriorityQueuesOnRandomWork() {
        Random random = new Random(77);
        List<PriorityQueue<Integer>> expected = List.of(new PriorityQueue<>(), new PriorityQueue<>());
        List<GenericRecursivePairingHeap<Integer>> heaps = List.of(new GenericRecursivePairingHeap<>(), new GenericRecursivePairingHeap<>());
        for (int i = 0; i < 20_000; i++) {
            int k = random.nextInt(2);
            int what = random.nextInt(100);
            if (what < 55) {
                int value = random.nextInt(400);
                expected.get(k).add(value);
                heaps.get(k).insert(value);
            } else if (what == 99) {
                expected.get(k).addAll(expected.get(1 - k));
                expected.get(1 - k).clear();
                heaps.get(k).merge(heaps.get(1 - k));
            } else if (!expected.get(k).isEmpty()) {
                assertEquals(expected.get(k).remove(), heaps.get(k).removeFirst());
            }
            assertEquals(expected.get(k).size(), heaps.get(k).size());
            assertEquals(expected.get(1 - k).size(), heaps.get(1 - k).size());
            if (i % 50 == 0) {
                check(heaps.get(k));
            }
        }
    }
}
