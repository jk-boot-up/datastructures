package com.jk.explore.sparsetablerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;

import org.junit.jupiter.api.Test;

class RecursiveSparseTableTest {

    @Test
    void oneDayIsTheColdestOfItself() {
        RecursiveSparseTable table = new RecursiveSparseTable(7);
        assertEquals(0, table.coldestDay(0, 0));
        assertEquals(1, table.rows());
    }

    @Test
    void theFirstOfSeveralIsTaken() {
        RecursiveSparseTable table = new RecursiveSparseTable(5, 2, 9, 2, 2);
        assertEquals(1, table.coldestDay(0, 4));
        assertEquals(3, table.coldestDay(2, 4));
        assertEquals(0, table.coldestDay(0, 0));
    }

    @Test
    void daysOutsideAreRefused() {
        RecursiveSparseTable table = new RecursiveSparseTable(1, 2, 3);
        assertThrows(IndexOutOfBoundsException.class, () -> table.coldestDay(-1, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> table.coldestDay(2, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> table.coldestDay(0, 3));
        assertThrows(IndexOutOfBoundsException.class, () -> new RecursiveSparseTable().coldestDay(0, 0));
    }

    @Test
    void theTableKeepsItsOwnTemperatures() {
        int[] days = {3, 1, 2};
        RecursiveSparseTable table = new RecursiveSparseTable(days);
        days[0] = -5;
        assertEquals(1, table.coldestDay(0, 2));
    }

    @Test
    void everyRangeAgreesWithReadingAllDays() {
        Random random = new Random(93);
        for (int n = 1; n <= 70; n++) {
            int[] days = new int[n];
            for (int i = 0; i < n; i++) {
                days[i] = random.nextInt(40) - 20;
            }
            RecursiveSparseTable table = new RecursiveSparseTable(days);
            for (int from = 0; from < n; from++) {
                int coldest = from;
                for (int to = from; to < n; to++) {
                    coldest = days[to] < days[coldest] ? to : coldest;
                    assertEquals(coldest, table.coldestDay(from, to));
                }
            }
        }
    }
}
