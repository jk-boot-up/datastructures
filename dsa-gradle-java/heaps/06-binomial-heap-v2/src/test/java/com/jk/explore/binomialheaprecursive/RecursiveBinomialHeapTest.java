package com.jk.explore.binomialheaprecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.PriorityQueue;
import java.util.Random;

import org.junit.jupiter.api.Test;

class RecursiveBinomialHeapTest {

    /** Checks one tree: its size, its order, and that the trees below it are 1/2, 1/4, ... of its size. */
    private static void check(Node node) {
        int nodes = 1;
        int half = node.size() / 2;
        for (Node below = node.below(); below != null; below = below.next()) {
            assertTrue(below.value() >= node.value());
            assertEquals(half, below.size());
            check(below);
            nodes += below.size();
            half /= 2;
        }
        assertEquals(node.size(), nodes);
    }

    private static void check(RecursiveBinomialHeap heap) {
        int nodes = 0;
        int before = 0;
        for (Node top = heap.root(); top != null; top = top.next()) {
            assertTrue(top.size() > before);
            before = top.size();
            nodes += top.size();
            check(top);
        }
        assertEquals(heap.size(), nodes);
    }

    private static void takesOut(RecursiveBinomialHeap heap, int... expected) {
        for (int value : expected) {
            assertEquals(value, heap.first());
            assertEquals(value, heap.removeFirst());
            check(heap);
        }
    }

    private static RecursiveBinomialHeap of(int... values) {
        RecursiveBinomialHeap heap = new RecursiveBinomialHeap();
        for (int value : values) {
            heap.insert(value);
        }
        check(heap);
        return heap;
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        RecursiveBinomialHeap heap = new RecursiveBinomialHeap();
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
        RecursiveBinomialHeap heap = of(4, 1, 7);
        RecursiveBinomialHeap other = of(5, 2);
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
        RecursiveBinomialHeap heap = of(4, 1, 7);
        heap.merge(new RecursiveBinomialHeap());
        heap.merge(heap);
        assertEquals(3, heap.size());
        RecursiveBinomialHeap empty = new RecursiveBinomialHeap();
        empty.merge(heap);
        takesOut(empty, 1, 4, 7);
    }

    @Test
    void manyComeOutInOrderHoweverTheyCameIn() {
        int n = 5000;
        RecursiveBinomialHeap rising = new RecursiveBinomialHeap();
        RecursiveBinomialHeap falling = new RecursiveBinomialHeap();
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
        List<RecursiveBinomialHeap> heaps = List.of(new RecursiveBinomialHeap(), new RecursiveBinomialHeap());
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
