package com.jk.explore.gapbuffer;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;

import org.junit.jupiter.api.Test;

class GapBufferTest {

    @Test
    void anEmptyTextCanBeTypedInto() {
        GapBuffer page = new GapBuffer(0);
        assertEquals("", page.text());
        assertFalse(page.deleteBefore());
        assertFalse(page.deleteAfter());
        page.type("hello");
        assertEquals("hello", page.text());
        assertEquals(5, page.length());
        assertEquals(5, page.cursor());
    }

    @Test
    void lettersGoInAtTheCursor() {
        GapBuffer page = new GapBuffer(4);
        page.type("ad");
        page.moveTo(1);
        page.type("bc");
        assertEquals("abcd", page.text());
        page.moveTo(0);
        page.type("_");
        page.moveTo(5);
        page.type("!");
        assertEquals("_abcd!", page.text());
    }

    @Test
    void deletingWorksOnBothSides() {
        GapBuffer page = new GapBuffer(8);
        page.type("abcdef");
        page.moveTo(3);
        assertTrue(page.deleteBefore());
        assertTrue(page.deleteAfter());
        assertEquals("abef", page.text());
        assertEquals('b', page.charAt(1));
        assertEquals('e', page.charAt(2));
        assertEquals(2, page.cursor());
    }

    @Test
    void placesOutsideTheTextAreRefused() {
        GapBuffer page = new GapBuffer(8);
        page.type("abc");
        assertThrows(IndexOutOfBoundsException.class, () -> page.moveTo(4));
        assertThrows(IndexOutOfBoundsException.class, () -> page.moveTo(-1));
        assertThrows(IndexOutOfBoundsException.class, () -> page.charAt(3));
    }

    @Test
    void itAgreesWithAStringBuilderOnRandomWork() {
        Random random = new Random(84);
        GapBuffer page = new GapBuffer(2);
        StringBuilder expected = new StringBuilder();
        int cursor = 0;
        for (int i = 0; i < 20_000; i++) {
            switch (random.nextInt(6)) {
                case 0 -> {
                    cursor = random.nextInt(expected.length() + 1);
                    page.moveTo(cursor);
                }
                case 1 -> {
                    assertEquals(cursor > 0, page.deleteBefore());
                    if (cursor > 0) {
                        expected.deleteCharAt(--cursor);
                    }
                }
                case 2 -> {
                    assertEquals(cursor < expected.length(), page.deleteAfter());
                    if (cursor < expected.length()) {
                        expected.deleteCharAt(cursor);
                    }
                }
                default -> {
                    char letter = (char) ('a' + random.nextInt(26));
                    page.type(letter);
                    expected.insert(cursor++, letter);
                }
            }
            assertEquals(cursor, page.cursor());
            assertEquals(expected.length(), page.length());
            if (i % 50 == 0) {
                assertEquals(expected.toString(), page.text());
            }
        }
    }
}
