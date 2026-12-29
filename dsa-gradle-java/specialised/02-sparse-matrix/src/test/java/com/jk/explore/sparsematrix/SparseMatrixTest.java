package com.jk.explore.sparsematrix;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class SparseMatrixTest {

    @Test
    void placesWithoutAnEntryAreZero() {
        SparseMatrix matrix = SparseMatrix.of(2, 3, new Entry(1, 2, 7), new Entry(0, 0, -4));
        assertEquals(-4, matrix.get(0, 0));
        assertEquals(0, matrix.get(0, 2));
        assertEquals(0, matrix.get(1, 0));
        assertEquals(7, matrix.get(1, 2));
        assertEquals(2, matrix.entries());
    }

    @Test
    void anEmptyMatrixHasOnlyZeros() {
        SparseMatrix matrix = SparseMatrix.of(3, 2);
        assertEquals(0, matrix.get(2, 1));
        assertArrayEquals(new long[3], matrix.times(5, 6));
        assertEquals(2, matrix.turned().rows());
        assertEquals(0, SparseMatrix.of(0, 0).entries());
    }

    @Test
    void wrongPlacesAreRefused() {
        SparseMatrix matrix = SparseMatrix.of(2, 2, new Entry(0, 1, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> matrix.get(2, 0));
        assertThrows(IndexOutOfBoundsException.class, () -> matrix.get(0, -1));
        assertThrows(IndexOutOfBoundsException.class, () -> SparseMatrix.of(2, 2, new Entry(0, 2, 1)));
        assertThrows(IllegalArgumentException.class, () -> SparseMatrix.of(2, 2, new Entry(0, 1, 1), new Entry(0, 1, 3)));
        assertThrows(IllegalArgumentException.class, () -> matrix.times(1));
    }

    @Test
    void itAgreesWithAFullTableOnRandomMatrices() {
        Random random = new Random(92);
        for (int round = 0; round < 200; round++) {
            int rows = 1 + random.nextInt(20);
            int columns = 1 + random.nextInt(20);
            int[][] table = new int[rows][columns];
            List<Entry> entries = new ArrayList<>();
            int[] numbers = new int[columns];
            for (int c = 0; c < columns; c++) {
                numbers[c] = random.nextInt(100) - 50;
                for (int r = 0; r < rows; r++) {
                    if (random.nextInt(5) == 0) {
                        table[r][c] = 1 + random.nextInt(9);
                        entries.add(new Entry(r, c, table[r][c]));
                    }
                }
            }
            Collections.shuffle(entries, random);
            SparseMatrix matrix = SparseMatrix.of(rows, columns, entries.toArray(new Entry[0]));
            SparseMatrix turned = matrix.turned();
            long[] sums = matrix.times(numbers);
            for (int r = 0; r < rows; r++) {
                long sum = 0;
                for (int c = 0; c < columns; c++) {
                    assertEquals(table[r][c], matrix.get(r, c));
                    assertEquals(table[r][c], turned.get(c, r));
                    sum += (long) table[r][c] * numbers[c];
                }
                assertEquals(sum, sums[r]);
            }
        }
    }
}
