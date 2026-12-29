package com.jk.explore.leftistheapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.PriorityQueue;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveLeftistHeapTest {

    /** Checks both rules, and returns the number of nodes on the way that always goes right. */
    private static int check(Node<Integer> node) {
        if (node == null) {
            return 0;
        }
        assertTrue(node.left() == null || node.left().value() >= node.value());
        assertTrue(node.right() == null || node.right().value() >= node.value());
        int left = check(node.left());
        int right = check(node.right());
        assertTrue(left >= right);
        assertEquals(right + 1, node.way());
        return right + 1;
    }

    private static void check(GenericRecursiveLeftistHeap<Integer> heap) {
        assertTrue((1L << check(heap.root())) - 1 <= heap.size());
    }

    private static void takesOut(GenericRecursiveLeftistHeap<Integer> heap, int... expected) {
        for (int value : expected) {
            assertEquals(value, heap.first());
            assertEquals(value, heap.removeFirst());
            check(heap);
        }
    }

    private static GenericRecursiveLeftistHeap<Integer> of(int... values) {
        GenericRecursiveLeftistHeap<Integer> heap = new GenericRecursiveLeftistHeap<>();
        for (int value : values) {
            heap.insert(value);
        }
        check(heap);
        return heap;
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        GenericRecursiveLeftistHeap<Integer> heap = new GenericRecursiveLeftistHeap<>();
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
        GenericRecursiveLeftistHeap<Integer> heap = of(4, 1, 7);
        GenericRecursiveLeftistHeap<Integer> other = of(5, 2);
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
        GenericRecursiveLeftistHeap<Integer> heap = of(4, 1, 7);
        heap.merge(new GenericRecursiveLeftistHeap<>());
        heap.merge(heap);
        assertEquals(3, heap.size());
        GenericRecursiveLeftistHeap<Integer> empty = new GenericRecursiveLeftistHeap<>();
        empty.merge(heap);
        takesOut(empty, 1, 4, 7);
    }

    @Test
    void manyComeOutInOrderHoweverTheyCameIn() {
        int n = 5000;
        GenericRecursiveLeftistHeap<Integer> rising = new GenericRecursiveLeftistHeap<>();
        GenericRecursiveLeftistHeap<Integer> falling = new GenericRecursiveLeftistHeap<>();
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
        List<GenericRecursiveLeftistHeap<Integer>> heaps = List.of(new GenericRecursiveLeftistHeap<>(), new GenericRecursiveLeftistHeap<>());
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
