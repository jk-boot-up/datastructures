package com.jk.explore.countminsketchgeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

class GenericCountMinSketchTest {

    @Test
    void anEmptyTableHasCountedNothing() {
        GenericCountMinSketch<String> table = new GenericCountMinSketch<>(3, 10);
        assertEquals(0, table.count("a"));
        assertEquals(0, table.count(""));
    }

    @Test
    void oneElementIsCountedExactly() {
        GenericCountMinSketch<String> table = new GenericCountMinSketch<>(4, 16);
        for (int i = 1; i <= 100; i++) {
            assertEquals(i, table.add("sea"));
        }
        assertEquals(100, table.count("sea"));
        for (int row = 0; row < 4; row++) {
            for (int column = 0; column < 16; column++) {
                assertEquals(column == table.column("sea", row) ? 100 : 0, table.counter(row, column));
            }
        }
    }

    @Test
    void aCountIsNeverTooSmall() {
        GenericCountMinSketch<String> table = new GenericCountMinSketch<>(3, 50);
        for (int i = 0; i < 300; i++) {
            for (int k = 0; k <= i % 7; k++) {
                table.add("x" + i);
            }
        }
        for (int i = 0; i < 300; i++) {
            assertTrue(table.count("x" + i) >= i % 7 + 1);
        }
    }

    @Test
    void mostCountsAreNearlyRight() {
        GenericCountMinSketch<String> table = new GenericCountMinSketch<>(5, 1000);
        for (int i = 0; i < 10_000; i++) {
            table.add("x" + i % 2000);
        }
        int wrong = 0;
        for (int i = 0; i < 2000; i++) {
            wrong += table.count("x" + i) > 5 + 27 ? 1 : 0;             // 27: e times all elements, for each column
        }
        assertTrue(wrong < 40, "wrong: " + wrong);
    }

    @Test
    void twoTablesCanBeAddedUp() {
        GenericCountMinSketch<String> one = new GenericCountMinSketch<>(3, 40);
        GenericCountMinSketch<String> other = new GenericCountMinSketch<>(3, 40);
        GenericCountMinSketch<String> both = new GenericCountMinSketch<>(3, 40);
        for (int i = 0; i < 500; i++) {
            (i % 3 == 0 ? one : other).add("x" + i % 60);
            both.add("x" + i % 60);
        }
        one.merge(other);
        for (int i = 0; i < 60; i++) {
            assertEquals(both.count("x" + i), one.count("x" + i));
        }
        assertThrows(IllegalArgumentException.class, () -> one.merge(new GenericCountMinSketch<>(3, 41)));
        assertThrows(IllegalArgumentException.class, () -> new GenericCountMinSketch<>(0, 5));
    }
}
