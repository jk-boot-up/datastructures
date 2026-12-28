package com.jk.explore.intervaltreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.StringJoiner;

import org.junit.jupiter.api.Test;

class GenericRecursiveIntervalTreeTest {

    private static final int HOURS = 12;

    /** Checks the latest ends and the order of the starts. @return the number of nodes */
    private static int check(Node<Integer> node, int from, int to) {
        if (node == null) {
            return 0;
        }
        int start = node.start();
        assertTrue(from <= start && start <= to);
        int latest = node.end();
        latest = node.left() == null ? latest : Math.max(latest, node.left().latest());
        latest = node.right() == null ? latest : Math.max(latest, node.right().latest());
        int kept = node.latest();
        assertEquals(latest, kept);
        return 1 + check(node.left(), from, start) + check(node.right(), start, to);
    }

    @Test
    void anEmptyCalendarIsFree() {
        GenericRecursiveIntervalTree<Integer> tree = new GenericRecursiveIntervalTree<>();
        assertNull(tree.anyClash(1, 2));
        assertEquals("", tree.clashes(1, 2));
        assertFalse(tree.remove(1, 2));
        assertEquals(0, tree.size());
    }

    @Test
    void anIntervalMustStartBeforeItEnds() {
        GenericRecursiveIntervalTree<Integer> tree = new GenericRecursiveIntervalTree<>();
        assertThrows(IllegalArgumentException.class, () -> tree.insert(2, 2));
        assertThrows(IllegalArgumentException.class, () -> tree.insert(3, 2));
        assertThrows(IllegalArgumentException.class, () -> tree.anyClash(2, 2));
        assertThrows(IllegalArgumentException.class, () -> tree.clashes(3, 2));
    }

    @Test
    void touchingIsNotClashing() {
        GenericRecursiveIntervalTree<Integer> tree = new GenericRecursiveIntervalTree<>();
        assertTrue(tree.insert(5, 7));
        assertNull(tree.anyClash(3, 5));
        assertNull(tree.anyClash(7, 9));
        assertNotNull(tree.anyClash(6, 7));
        assertNotNull(tree.anyClash(1, 9));
    }

    @Test
    void theSameStartMayHaveSeveralEnds() {
        GenericRecursiveIntervalTree<Integer> tree = new GenericRecursiveIntervalTree<>();
        assertTrue(tree.insert(5, 7));
        assertTrue(tree.insert(5, 6));
        assertTrue(tree.insert(5, 9));
        assertFalse(tree.insert(5, 6));
        assertEquals("5-6, 5-7, 5-9", tree.clashes(5, 6));
        assertEquals("5-9", tree.clashes(8, 10));
        assertTrue(tree.remove(5, 7));
        assertFalse(tree.remove(5, 7));
        assertEquals("5-6, 5-9", tree.clashes(1, 10));
    }

    @Test
    void itAgreesWithAPlainTableOnRandomWork() {
        Random random = new Random(109);
        boolean[][] in = new boolean[HOURS][HOURS + 1];
        GenericRecursiveIntervalTree<Integer> tree = new GenericRecursiveIntervalTree<>();
        int size = 0;
        for (int round = 0; round < 20_000; round++) {
            int start = random.nextInt(HOURS);
            int end = start + 1 + random.nextInt(HOURS - start);
            if (random.nextInt(3) == 0) {
                assertEquals(!in[start][end], tree.insert(start, end));
                size += in[start][end] ? 0 : 1;
                in[start][end] = true;
            } else {
                assertEquals(in[start][end], tree.remove(start, end));
                size -= in[start][end] ? 1 : 0;
                in[start][end] = false;
            }
            assertEquals(size, tree.size());
            assertEquals(size, check(tree.root(), 0, HOURS));
            int from = random.nextInt(HOURS);
            int to = from + 1 + random.nextInt(HOURS - from);
            StringJoiner expected = new StringJoiner(", ");
            for (int s = 0; s < to; s++) {
                for (int e = from + 1; e <= HOURS; e++) {
                    if (in[s][e]) {
                        expected.add(s + "-" + e);
                    }
                }
            }
            assertEquals(expected.toString(), tree.clashes(from, to));
            Node<Integer> any = tree.anyClash(from, to);
            assertEquals(expected.length() > 0, any != null);
            assertTrue(any == null || any.start() < to && from < any.end());
        }
    }
}
