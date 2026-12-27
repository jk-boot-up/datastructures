package com.jk.explore.circularbuffer;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.Random;

import org.junit.jupiter.api.Test;

/** Every behaviour the circular buffer must have, including its edge cases. */
class CircularBufferTest {

    private static CircularBuffer of(int capacity, String... values) {
        CircularBuffer b = new CircularBuffer(capacity);
        for (String v : values) {
            b.write(v);
        }
        return b;
    }

    @Test
    void aNewBufferIsEmpty() {
        CircularBuffer b = of(3);
        assertTrue(b.isEmpty());
        assertEquals("[]", b.display());
        assertEquals("| - | - | - |", b.places());
        assertThrows(IllegalStateException.class, b::read);
    }

    @Test
    void readingGivesTheOldestFirst() {
        CircularBuffer b = of(3, "a", "b");
        assertEquals("a", b.read());
        assertEquals("b", b.read());
        assertTrue(b.isEmpty());
    }

    @Test
    void aFullBufferReplacesItsOldestElement() {
        CircularBuffer b = of(3, "a", "b", "c");
        assertTrue(b.isFull());
        assertEquals("a", b.write("d"));
        assertEquals("[b, c, d]", b.display());
        assertEquals("| d | b | c |", b.places());
        assertEquals(3, b.size());
    }

    @Test
    void writingWithRoomReplacesNothing() {
        assertNull(of(2, "a").write("b"));
    }

    @Test
    void aBufferOfOnePlaceKeepsTheNewest() {
        CircularBuffer b = of(1, "a", "b", "c");
        assertEquals("[c]", b.display());
        assertEquals("c", b.read());
    }

    @Test
    void positionsOutsideTheElementsAreRefused() {
        CircularBuffer b = of(5, "a", "b");
        assertEquals("b", b.get(1));
        assertThrows(IndexOutOfBoundsException.class, () -> b.get(2));
        assertThrows(IndexOutOfBoundsException.class, () -> b.get(-1));
        assertThrows(IllegalArgumentException.class, () -> of(0));
    }

    @Test
    void itAlwaysHoldsTheNewestElementsOnRandomWork() {
        Random random = new Random(3);
        ArrayDeque<String> expected = new ArrayDeque<>();
        CircularBuffer b = of(7);
        for (int i = 0; i < 5_000; i++) {
            if (random.nextInt(3) > 0) {
                if (expected.size() == 7) {
                    assertEquals(expected.removeFirst(), b.write("v" + i));
                } else {
                    assertNull(b.write("v" + i));
                }
                expected.addLast("v" + i);
            } else if (!b.isEmpty()) {
                assertEquals(expected.removeFirst(), b.read());
            }
            assertEquals(expected.toString(), b.display());
        }
    }
}
