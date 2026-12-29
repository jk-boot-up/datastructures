package com.jk.explore.rope;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;

import org.junit.jupiter.api.Test;

class RopeTest {

    /** Checks what every joint knows, and that no joint leans to one side. @return the letters below the node */
    private static int check(Node node) {
        if (node.isPiece()) {
            assertTrue(node.length > 0);
            assertEquals(1, node.pieces);
            return node.length;
        }
        assertEquals(node.left.pieces + node.right.pieces, node.pieces);
        assertFalse(node.leans());
        assertSame(node, node.left.above);
        assertSame(node, node.right.above);
        assertEquals(node.length, check(node.left) + check(node.right));
        return node.length;
    }

    @Test
    void anEmptyTextCanGrow() {
        Rope text = new Rope("");
        assertEquals("", text.text());
        assertEquals(0, text.pieces());
        text.insert(0, "");
        text.delete(0, 0);
        text.insert(0, "abc");
        assertEquals("abc", text.text());
        assertEquals(3, text.length());
        text.delete(0, 3);
        assertEquals("", text.text());
    }

    @Test
    void textGoesInAtEveryPlace() {
        Rope text = new Rope("bf");
        text.insert(0, "a");
        text.insert(2, "cde");
        text.insert(6, "g");
        text.insert(4, "__");
        assertEquals("abcd__efg", text.text());
        for (int i = 0; i < 9; i++) {
            assertEquals("abcd__efg".charAt(i), text.charAt(i));
        }
    }

    @Test
    void lettersAreDeletedAcrossPieces() {
        Rope text = new Rope("abc");
        text.insert(3, "def");
        text.insert(6, "ghi");
        text.delete(2, 7);
        assertEquals("abhi", text.text());
        assertEquals(2, text.pieces());
        text.delete(0, 1);
        text.delete(2, 3);
        assertEquals("bh", text.text());
        text.delete(1, 1);
        text.delete(0, 2);
        assertEquals(0, text.length());
    }

    @Test
    void placesOutsideTheTextAreRefused() {
        Rope text = new Rope("abc");
        assertThrows(IndexOutOfBoundsException.class, () -> text.charAt(3));
        assertThrows(IndexOutOfBoundsException.class, () -> text.insert(4, "x"));
        assertThrows(IndexOutOfBoundsException.class, () -> text.delete(-1, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> text.delete(2, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> text.delete(2, 4));
        assertEquals("abc", text.text());
    }

    @Test
    void theWaysStayShortWhenAllIsTypedAtTheEnd() {
        Rope text = new Rope("");
        for (int i = 0; i < 20_000; i++) {
            text.insert(i, "x");
        }
        check(text.top());
        text.steps().reset();
        text.charAt(19_999);
        assertTrue(text.steps().steps() <= 26, "steps: " + text.steps().steps());
    }

    @Test
    void itAgreesWithAStringBuilderOnRandomWork() {
        Random random = new Random(87);
        Rope text = new Rope("");
        StringBuilder expected = new StringBuilder();
        for (int i = 0; i < 6000; i++) {
            int place = random.nextInt(expected.length() + 1);
            if (random.nextInt(5) < 3) {
                String typed = "abcdefghij".substring(random.nextInt(10));
                text.insert(place, typed);
                expected.insert(place, typed);
            } else {
                int to = Math.min(expected.length(), place + random.nextInt(i % 500 == 0 ? 2000 : 20));
                text.delete(place, to);
                expected.delete(place, to);
            }
            assertEquals(expected.length(), text.length());
            if (i % 20 == 0) {
                assertEquals(expected.toString(), text.text());
                if (text.pieces() > 0) {
                    check(text.top());
                }
            }
        }
    }
}
