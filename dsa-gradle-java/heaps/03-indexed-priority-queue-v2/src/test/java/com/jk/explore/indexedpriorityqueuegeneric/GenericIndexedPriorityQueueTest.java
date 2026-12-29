package com.jk.explore.indexedpriorityqueuegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Comparator;
import java.util.List;
import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericIndexedPriorityQueueTest {

    /** Checks the order of the heap, and that the two arrays agree with each other. */
    private static void check(GenericIndexedPriorityQueue<Integer> queue, int items) {
        for (int place = 0; place < queue.size(); place++) {
            int item = queue.itemAt(place);
            assertEquals(place, queue.placeOf(item));
            assertTrue(queue.priorityOf(queue.itemAt((Math.max(place, 1) - 1) / 2)) <= queue.priorityOf(item));
        }
        int in = 0;
        for (int item = 0; item < items; item++) {
            in += queue.contains(item) ? 1 : 0;
        }
        assertEquals(queue.size(), in);
    }

    @Test
    void anEmptyQueueHasNoFirst() {
        GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(3);
        assertEquals("underflow: the queue is empty", assertThrows(IllegalStateException.class, queue::first).getMessage());
        assertThrows(IllegalStateException.class, queue::removeFirst);
        assertFalse(queue.contains(0));
        assertEquals(-1, queue.placeOf(2));
        assertThrows(IllegalArgumentException.class, () -> queue.priorityOf(1));
        assertThrows(IndexOutOfBoundsException.class, () -> queue.itemAt(0));
    }

    @Test
    void anItemIsInOnlyOnce() {
        GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(3);
        assertTrue(queue.insert(1, 50));
        assertFalse(queue.insert(1, 20));
        assertEquals(50, queue.priorityOf(1));
        assertEquals(1, queue.size());
    }

    @Test
    void aChangeMovesAnItemBothWays() {
        GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(4);
        for (int item = 0; item < 4; item++) {
            queue.insert(item, 10 * item);
        }
        assertEquals(0, queue.first());
        assertTrue(queue.change(3, -5));
        assertEquals(3, queue.first());
        assertTrue(queue.change(3, 99));
        assertEquals(0, queue.first());
        check(queue, 4);
        queue.remove(2);
        assertFalse(queue.change(2, 1));
    }

    @Test
    void anyItemCanBeTakenOutAndPutInAgain() {
        for (int gone = 0; gone < 7; gone++) {
            GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(7);
            for (int item = 0; item < 7; item++) {
                queue.insert(item, (item * 3) % 7);
            }
            assertTrue(queue.remove(gone));
            assertFalse(queue.remove(gone));
            assertFalse(queue.contains(gone));
            check(queue, 7);
            assertTrue(queue.insert(gone, -1));
            assertEquals(gone, queue.first());
            check(queue, 7);
        }
    }

    @Test
    void theReplacementCanAlsoClimb() {
        GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(7);
        int[] priorities = {1, 10, 2, 11, 12, 3, 4};    // taking out item 3 brings a 4 below the 10
        for (int item = 0; item < 7; item++) {
            queue.insert(item, priorities[item]);
        }
        queue.remove(3);
        assertEquals(1, queue.placeOf(6));
        check(queue, 7);
    }

    @Test
    void itAgreesWithASortedSetOnRandomWork() {
        Random random = new Random(76);
        int items = 200;
        TreeSet<List<Integer>> expected = new TreeSet<>(Comparator.comparing((List<Integer> e) -> e.get(0)).thenComparing(e -> e.get(1)));
        Integer[] now = new Integer[items];
        GenericIndexedPriorityQueue<Integer> queue = new GenericIndexedPriorityQueue<>(items);
        for (int i = 0; i < 20_000; i++) {
            int item = random.nextInt(items);
            int priority = random.nextInt(1000);
            switch (random.nextInt(4)) {
                case 0 -> assertEquals(now[item] == null, queue.insert(item, priority));
                case 1 -> assertEquals(now[item] != null, queue.change(item, priority));
                case 2 -> {
                    assertEquals(now[item] != null, queue.remove(item));
                    priority = -1;
                }
                default -> {
                    if (expected.isEmpty()) {
                        continue;
                    }
                    assertEquals(expected.first().get(0), queue.priorityOf(queue.first()));
                    item = queue.removeFirst();
                    priority = -1;
                }
            }
            if (now[item] != null) {
                expected.remove(List.of(now[item], item));
            }
            // an insert of an item that is in, and a change of one that is not, leave everything as it was
            now[item] = priority == -1 || !queue.contains(item) ? null : queue.priorityOf(item);
            if (now[item] != null) {
                expected.add(List.of(now[item], item));
            }
            assertEquals(expected.size(), queue.size());
            if (i % 50 == 0) {
                check(queue, items);
            }
        }
    }
}
