package com.jk.explore.fibonacciheapgeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericFibonacciHeapTest {

    /** Checks a ring and all that is below it, and returns the number of nodes. */
    private static int check(Node<Integer> ring, Node<Integer> above) {
        int nodes = 0;
        int inRing = 0;
        Node<Integer> node = ring;
        do {
            inRing++;
            assertSame(node, node.right().left());
            assertSame(above, node.above());
            assertTrue(above == null || above.value() <= node.value());
            assertFalse(above == null && node.lostOne());
            int below = node.below() == null ? 0 : check(node.below(), node);
            assertEquals(node.below() == null, node.children() == 0);
            int least = 1;                      // with 0, 1, 2, 3, ... children at least 1, 2, 3, 5, ... nodes
            int next = 2;
            for (int i = 0; i < node.children(); i++) {
                int sum = least + next;
                least = next;
                next = sum;
            }
            assertTrue(below + 1 >= least, "a thin tree");
            nodes += below + 1;
            node = node.right();
        } while (node != ring);
        assertTrue(above == null || above.children() == inRing);
        return nodes;
    }

    private static void check(GenericFibonacciHeap<Integer> heap) {
        assertEquals(heap.size(), heap.size() == 0 ? 0 : check(heap.first(), null));
    }

    private static GenericFibonacciHeap<Integer> of(int... values) {
        GenericFibonacciHeap<Integer> heap = new GenericFibonacciHeap<>();
        for (int value : values) {
            heap.insert(value);
        }
        check(heap);
        return heap;
    }

    private static void takesOut(GenericFibonacciHeap<Integer> heap, int... expected) {
        for (int value : expected) {
            assertEquals(value, heap.first().value());
            assertEquals(value, heap.removeFirst());
            check(heap);
        }
        assertEquals(0, heap.size());
    }

    @Test
    void anEmptyHeapHasNoFirst() {
        GenericFibonacciHeap<Integer> heap = new GenericFibonacciHeap<>();
        assertEquals("underflow: the heap is empty", assertThrows(IllegalStateException.class, heap::first).getMessage());
        assertThrows(IllegalStateException.class, heap::removeFirst);
    }

    @Test
    void theSmallestComesOutFirstAndEqualOnesBoth() {
        takesOut(of(5, 3, 8, 3, 1, 9, 1), 1, 1, 3, 3, 5, 8, 9);
    }

    @Test
    void mergingTakesEverythingAndLeavesTheOtherEmpty() {
        GenericFibonacciHeap<Integer> heap = of(4, 1, 7);
        GenericFibonacciHeap<Integer> other = of(5, 0);
        heap.merge(other);
        heap.merge(other);
        heap.merge(heap);
        check(heap);
        assertEquals(0, other.size());
        assertThrows(IllegalStateException.class, other::first);
        other.merge(heap);
        takesOut(other, 0, 1, 4, 5, 7);
    }

    @Test
    void aValueCanOnlyBecomeSmaller() {
        GenericFibonacciHeap<Integer> heap = of(5);
        Node<Integer> node = heap.insert(8);
        assertThrows(IllegalArgumentException.class, () -> heap.decrease(node, 9));
        heap.decrease(node, 8);
        assertEquals(5, heap.first().value());
        heap.decrease(node, 2);
        assertSame(node, heap.first());
        takesOut(heap, 2, 5);
    }

    @Test
    void aNodeThatLosesTwoIsTakenOffToo() {
        GenericFibonacciHeap<Integer> heap = of(3, 12, 7, 15, 9);
        Node<Integer> twenty = heap.insert(20);
        Node<Integer> eleven = heap.insert(11);
        heap.insert(18);
        Node<Integer> fourteen = heap.insert(14);
        heap.removeFirst();
        assertSame(eleven, twenty.above());
        assertSame(eleven, fourteen.above());
        heap.decrease(twenty, 6);
        assertTrue(eleven.lostOne());
        assertNotNull(eleven.above());
        heap.decrease(fourteen, 5);
        assertNull(eleven.above());
        assertFalse(eleven.lostOne());
        takesOut(heap, 5, 6, 7, 9, 11, 12, 15, 18);
    }

    @Test
    void itAgreesWithAPlainListOnRandomWork() {
        Random random = new Random(78);
        List<Node<Integer>> in = new ArrayList<>();
        GenericFibonacciHeap<Integer> heap = new GenericFibonacciHeap<>();
        for (int i = 0; i < 20_000; i++) {
            int what = random.nextInt(10);
            if (what < 4 || in.isEmpty()) {
                in.add(heap.insert(random.nextInt(100_000)));
            } else if (what < 8) {
                Node<Integer> node = in.get(random.nextInt(in.size()));
                heap.decrease(node, node.value() - random.nextInt(20_000));
            } else {
                Node<Integer> first = heap.first();
                for (Node<Integer> node : in) {
                    assertTrue(first.value() <= node.value());
                }
                assertTrue(in.remove(first));
                assertEquals(first.value(), heap.removeFirst());
            }
            assertEquals(in.size(), heap.size());
            if (i % 50 == 0) {
                check(heap);
            }
        }
    }
}
