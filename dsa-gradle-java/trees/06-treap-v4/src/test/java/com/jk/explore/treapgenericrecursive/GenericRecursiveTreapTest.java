package com.jk.explore.treapgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericRecursiveTreapTest {

    private static String shape(GenericRecursiveTreap<Integer> tree) {
        return GenericRecursiveTreapDemo.shape(tree.root());
    }

    /** Checks that no node has a higher number below it. */
    private static void check(Node<Integer> node) {
        if (node != null) {
            assertTrue(node.left() == null || node.left().draw() <= node.draw());
            assertTrue(node.right() == null || node.right().draw() <= node.draw());
            check(node.left());
            check(node.right());
        }
    }

    @Test
    void anEmptyTreapHasNothing() {
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        assertFalse(tree.contains(1));
        assertFalse(tree.remove(1));
        assertEquals("", tree.toString());
        assertNull(tree.root());
    }

    @Test
    void theHighestDrawIsAtTheTop() {
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        assertTrue(tree.insert(1, 5));
        assertTrue(tree.insert(2, 9));
        assertTrue(tree.insert(3, 7));
        assertEquals("(1:5 2:9 3:7)", shape(tree));
    }

    @Test
    void theShapeDependsOnTheDrawsAndNotOnTheOrder() {
        int[] draws = {31, 41, 59, 26, 53, 58, 97, 93};
        Set<String> shapes = new HashSet<>();
        List<Integer> keys = new ArrayList<>(List.of(0, 1, 2, 3, 4, 5, 6, 7));
        for (int round = 0; round < 50; round++) {
            Collections.shuffle(keys, new Random(round));
            GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
            for (int key : keys) {
                tree.insert(key, draws[key]);
            }
            shapes.add(shape(tree));
        }
        assertEquals(1, shapes.size());
    }

    @Test
    void aKeyIsKeptOnce() {
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        assertTrue(tree.insert(2, 5));
        assertFalse(tree.insert(2, 9));
        assertFalse(tree.insert(2));
        assertEquals(1, tree.size());
        assertEquals("2:5", shape(tree));
    }

    @Test
    void removingMergesTheTwoSides() {
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        tree.insert(1, 7);
        tree.insert(2, 3);
        tree.insert(3, 9);
        tree.insert(4, 1);
        tree.insert(5, 8);
        assertTrue(tree.remove(3));
        assertEquals("((- 1:7 (- 2:3 4:1)) 5:8 -)", shape(tree));
        assertFalse(tree.remove(3));
        assertEquals(4, tree.size());
    }

    @Test
    void sortedKeysMakeALowTree() {
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        for (int i = 0; i < 100_000; i++) {
            tree.insert(i);
        }
        tree.steps().reset();
        for (int i = 0; i < 100_000; i++) {
            assertTrue(tree.contains(i));
        }
        assertTrue(tree.steps().compares() < 100_000L * 30);
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(73);
        TreeSet<Integer> expected = new TreeSet<>();
        GenericRecursiveTreap<Integer> tree = new GenericRecursiveTreap<>();
        for (int i = 0; i < 20_000; i++) {
            int key = random.nextInt(300);
            if (random.nextBoolean()) {
                assertEquals(expected.add(key), tree.insert(key));
            } else {
                assertEquals(expected.remove(key), tree.remove(key));
            }
            int probe = random.nextInt(300);
            assertEquals(expected.contains(probe), tree.contains(probe));
            assertEquals(expected.size(), tree.size());
            if (i % 50 == 0) {
                check(tree.root());
                assertEquals(expected.toString(), "[" + tree + "]");
            }
        }
    }
}
