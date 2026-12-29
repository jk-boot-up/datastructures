package com.jk.explore.disjointsetgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveDisjointSetTest {

    private static GenericRecursiveDisjointSet<String> of(int n) {
        GenericRecursiveDisjointSet<String> set = new GenericRecursiveDisjointSet<>(n);
        for (int i = 0; i < n; i++) {
            assertEquals(i, set.add("e" + i));
        }
        return set;
    }

    @Test
    void everyElementStartsAlone() {
        GenericRecursiveDisjointSet<String> set = of(3);
        assertEquals(3, set.groups());
        assertEquals(2, set.find(2));
        assertTrue(set.connected(1, 1));
        assertFalse(set.connected(0, 1));
        assertEquals("e2", set.element(2));
    }

    @Test
    void joiningTwiceChangesNothing() {
        GenericRecursiveDisjointSet<String> set = of(4);
        assertTrue(set.join(0, 1));
        assertFalse(set.join(1, 0));
        assertFalse(set.join(2, 2));
        assertTrue(set.join(2, 1));
        assertEquals(2, set.groups());
        assertEquals(3, set.members(2));
        assertEquals(1, set.members(3));
    }

    @Test
    void theLargerGroupKeepsItsTop() {
        GenericRecursiveDisjointSet<String> set = of(4);
        set.join(1, 2);
        set.join(3, 2);
        assertEquals(1, set.find(3));
        set.join(0, 3);
        assertEquals(1, set.find(0));
    }

    @Test
    void aSearchMakesTheWayShort() {
        GenericRecursiveDisjointSet<String> set = of(8);
        for (int half = 1; half < 8; half *= 2) {
            for (int i = 0; i < 8; i += 2 * half) {
                set.join(i, i + half);
            }
        }
        assertEquals(6, set.above(7));
        assertEquals(0, set.find(7));
        assertEquals(0, set.above(7));
        assertEquals(0, set.above(6));
        assertEquals(4, set.above(5));
    }

    @Test
    void wrongNumbersAndTooManyElementsAreRefused() {
        GenericRecursiveDisjointSet<String> set = of(2);
        assertThrows(IllegalStateException.class, () -> set.add("x"));
        assertThrows(IndexOutOfBoundsException.class, () -> set.find(2));
        assertThrows(IndexOutOfBoundsException.class, () -> set.join(0, -1));
    }

    @Test
    void itAgreesWithPlainGroupNumbersOnRandomWork() {
        Random random = new Random(83);
        for (int round = 0; round < 50; round++) {
            int n = 1 + random.nextInt(100);
            GenericRecursiveDisjointSet<String> set = of(n);
            int[] group = new int[n];
            Arrays.setAll(group, i -> i);
            for (int i = 0; i < 2 * n; i++) {
                int a = random.nextInt(n);
                int b = random.nextInt(n);
                int one = group[a];
                int other = group[b];
                assertEquals(one == other, set.connected(a, b));
                if (random.nextInt(3) == 0) {
                    assertEquals(one != other, set.join(a, b));
                    Arrays.setAll(group, k -> group[k] == other ? one : group[k]);
                }
                assertEquals(Arrays.stream(group).filter(g -> g == group[a]).count(), set.members(a));
                assertEquals(Arrays.stream(group).distinct().count(), set.groups());
            }
        }
    }
}
