package com.jk.explore.stackgeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayDeque;
import java.util.Random;

import org.junit.jupiter.api.Test;

/** Every behaviour the stack must have, including its edge cases. */
class GenericStackTest {

    private static GenericStack<String> of(int capacity, String... values) {
        GenericStack<String> s = new GenericStack<>(capacity);
        for (String v : values) {
            s.push(v);
        }
        return s;
    }

    @Test
    void aNewStackIsEmpty() {
        GenericStack<String> s = of(3);
        assertTrue(s.isEmpty());
        assertFalse(s.isFull());
        assertEquals(-1, s.top());
        assertEquals("[]", s.display());
    }

    @Test
    void theLastElementInIsTheFirstOut() {
        GenericStack<String> s = of(3, "a", "b", "c");
        assertEquals("c", s.pop());
        assertEquals("b", s.pop());
        assertEquals("a", s.pop());
        assertTrue(s.isEmpty());
    }

    @Test
    void peekLeavesTheElement() {
        GenericStack<String> s = of(3, "a", "b");
        assertEquals("b", s.peek());
        assertEquals(2, s.size());
    }

    @Test
    void anEmptyStackUnderflows() {
        IllegalStateException e = assertThrows(IllegalStateException.class, () -> of(2).pop());
        assertEquals("underflow: the stack is empty", e.getMessage());
        assertThrows(IllegalStateException.class, () -> of(2).peek());
    }

    @Test
    void aFullStackOverflowsAndIsUnchanged() {
        GenericStack<String> s = of(2, "a", "b");
        assertTrue(s.isFull());
        IllegalStateException e = assertThrows(IllegalStateException.class, () -> s.push("c"));
        assertEquals("overflow: the stack is full (2 of 2)", e.getMessage());
        assertEquals("[a, b <- top]", s.toString());
    }

    @Test
    void searchCountsDownFromTheTop() {
        GenericStack<String> s = of(5, "a", "b", "a", "c");
        assertEquals(0, s.search("c"));
        assertEquals(1, s.search("a"));
        assertEquals(2, s.search("b"));
        assertEquals(-1, s.search("z"));
    }

    @Test
    void pushPopAndPeekAreOneStepEach() {
        GenericStack<String> s = of(5, "a", "b", "c");
        s.steps().reset();
        s.push("d");
        s.peek();
        s.pop();
        assertEquals(3, s.steps().steps());
    }

    @Test
    void aCapacityBelowOneIsRefused() {
        assertThrows(IllegalArgumentException.class, () -> new GenericStack<>(0));
    }

    @Test
    void itBehavesLikeTheJdkStackOnRandomWork() {
        Random random = new Random(7);
        ArrayDeque<String> expected = new ArrayDeque<>();
        GenericStack<String> s = new GenericStack<>(50);
        for (int i = 0; i < 5_000; i++) {
            if (random.nextBoolean() && !s.isFull()) {
                s.push("v" + i);
                expected.push("v" + i);
            } else if (!s.isEmpty()) {
                assertEquals(expected.pop(), s.pop());
            }
            assertEquals(expected.size(), s.size());
            assertEquals(expected.peek(), s.isEmpty() ? null : s.peek());
        }
    }

    @Test
    void bracketsAreClosedInTheReverseOrderTheyOpened() {
        assertTrue(Brackets.balanced("({[]})"));
        assertTrue(Brackets.balanced("a(b)c[d]{e}"));
        assertTrue(Brackets.balanced(""));
        assertFalse(Brackets.balanced("([)]"));
        assertFalse(Brackets.balanced("(("));
        assertFalse(Brackets.balanced("())"));
    }
}
