package com.jk.explore.dequegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.Random;

import org.junit.jupiter.api.Test;

/** Every behaviour the deque must have, including its edge cases. */
class GenericDequeTest {

    private static GenericDeque<String> of(int capacity, String... values) {
        GenericDeque<String> d = new GenericDeque<>(capacity);
        for (String v : values) {
            d.insertRear(v);
        }
        return d;
    }

    @Test
    void elementsJoinAtBothEnds() {
        GenericDeque<String> d = of(4, "b", "c");
        d.insertFront("a");
        assertEquals("[a, b, c]", d.display());
        assertEquals("| b | c | - | a |", d.places());
        assertEquals("a", d.front());
        assertEquals("c", d.rear());
    }

    @Test
    void elementsLeaveFromBothEnds() {
        GenericDeque<String> d = of(4, "a", "b", "c");
        assertEquals("a", d.deleteFront());
        assertEquals("c", d.deleteRear());
        assertEquals("b", d.deleteRear());
        assertTrue(d.isEmpty());
    }

    @Test
    void growingKeepsTheOrderOfAWrappedArray() {
        GenericDeque<String> d = of(3, "b", "c");
        d.insertFront("a");
        d.steps().reset();
        d.insertRear("d");
        assertEquals("[a, b, c, d]", d.display());
        assertEquals(6, d.capacity());
        assertEquals(3, d.steps().copies());
        assertEquals(0, d.frontIndex());
    }

    @Test
    void anEmptyDequeUnderflowsAtBothEnds() {
        IllegalStateException e = assertThrows(IllegalStateException.class, () -> of(2).deleteFront());
        assertEquals("underflow: the deque is empty", e.getMessage());
        assertThrows(IllegalStateException.class, () -> of(2).deleteRear());
        assertThrows(IllegalStateException.class, () -> of(2).front());
        assertThrows(IllegalStateException.class, () -> of(2).rear());
        assertThrows(IllegalArgumentException.class, () -> of(0));
    }

    @Test
    void itBehavesLikeTheJdkDequeOnRandomWork() {
        Random random = new Random(5);
        ArrayDeque<String> expected = new ArrayDeque<>();
        GenericDeque<String> d = of(1);
        for (int i = 0; i < 5_000; i++) {
            int choice = random.nextInt(5);
            if (choice == 0) {
                d.insertFront("v" + i);
                expected.addFirst("v" + i);
            } else if (choice <= 2) {
                d.insertRear("v" + i);
                expected.addLast("v" + i);
            } else if (!expected.isEmpty()) {
                assertEquals(choice == 3 ? expected.removeFirst() : expected.removeLast(),
                        choice == 3 ? d.deleteFront() : d.deleteRear());
            }
            assertEquals(expected.size(), d.size());
        }
        assertEquals(expected.toString(), d.display());
    }
}
