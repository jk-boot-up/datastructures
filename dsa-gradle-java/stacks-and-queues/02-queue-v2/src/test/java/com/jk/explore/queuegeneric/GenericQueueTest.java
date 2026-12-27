package com.jk.explore.queuegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.Random;

import org.junit.jupiter.api.Test;

/** Every behaviour the queue must have, including its edge cases. */
class GenericQueueTest {

    private static GenericQueue<String> of(String... values) {
        GenericQueue<String> q = new GenericQueue<>();
        for (String v : values) {
            q.enqueue(v);
        }
        return q;
    }

    @Test
    void aNewQueueIsEmpty() {
        GenericQueue<String> q = of();
        assertTrue(q.isEmpty());
        assertEquals(0, q.size());
        assertEquals("front and rear: empty", q.display());
    }

    @Test
    void theFirstElementInIsTheFirstOut() {
        GenericQueue<String> q = of("a", "b", "c");
        assertEquals("front -> a -> b -> c <- rear", q.display());
        assertEquals("a", q.dequeue());
        assertEquals("b", q.dequeue());
        assertEquals("c", q.dequeue());
        assertTrue(q.isEmpty());
    }

    @Test
    void frontAndRearLeaveTheElements() {
        GenericQueue<String> q = of("a", "b");
        assertEquals("a", q.front());
        assertEquals("b", q.rear());
        assertEquals(2, q.size());
    }

    @Test
    void theQueueWorksAgainAfterBecomingEmpty() {
        GenericQueue<String> q = of("a");
        q.dequeue();
        q.enqueue("b");
        assertEquals("b", q.front());
        assertEquals("b", q.rear());
    }

    @Test
    void anEmptyQueueUnderflows() {
        IllegalStateException e = assertThrows(IllegalStateException.class, () -> of().dequeue());
        assertEquals("underflow: the queue is empty", e.getMessage());
        assertThrows(IllegalStateException.class, () -> of().front());
        assertThrows(IllegalStateException.class, () -> of().rear());
    }

    @Test
    void searchCountsWhoIsAhead() {
        GenericQueue<String> q = of("a", "b", "c", "b");
        assertEquals(0, q.search("a"));
        assertEquals(1, q.search("b"));
        assertEquals(-1, q.search("z"));
    }

    @Test
    void itBehavesLikeTheJdkQueueOnRandomWork() {
        Random random = new Random(11);
        ArrayDeque<String> expected = new ArrayDeque<>();
        GenericQueue<String> q = of();
        for (int i = 0; i < 5_000; i++) {
            if (random.nextInt(5) < 3) {
                q.enqueue("v" + i);
                expected.addLast("v" + i);
            } else if (!q.isEmpty()) {
                assertEquals(expected.removeFirst(), q.dequeue());
            }
            assertEquals(expected.size(), q.size());
            assertEquals(expected.peekLast(), q.isEmpty() ? null : q.rear());
        }
    }
}
