package com.jk.explore.binarysearchtreegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericBinarySearchTreeTest {

    private static GenericBinarySearchTree<Integer> tree(int... keys) {
        GenericBinarySearchTree<Integer> tree = new GenericBinarySearchTree<>();
        for (int key : keys) {
            assertTrue(tree.insert(key));
        }
        return tree;
    }

    private static String shape(GenericBinarySearchTree<Integer> tree) {
        return GenericBinarySearchTreeDemo.shape(tree.root());
    }

    @Test
    void anEmptyTreeHasNothing() {
        GenericBinarySearchTree<Integer> tree = tree();
        assertFalse(tree.contains(1));
        assertFalse(tree.remove(1));
        assertEquals("", tree.toString());
        assertThrows(IllegalStateException.class, tree::min);
        assertThrows(IllegalStateException.class, tree::max);
    }

    @Test
    void smallerGoesLeftAndLargerRight() {
        GenericBinarySearchTree<Integer> tree = tree(5, 2, 8, 1, 3);
        assertEquals("((1 2 3) 5 8)", shape(tree));
        assertEquals("1, 2, 3, 5, 8", tree.toString());
        assertEquals(1, tree.min());
        assertEquals(8, tree.max());
        assertFalse(tree.insert(3));
        assertEquals(5, tree.size());
    }

    @Test
    void walkingInOrderLeavesTheTreeAsItWas() {
        GenericBinarySearchTree<Integer> tree = tree(5, 2, 8, 1, 3, 7, 9, 4);
        String before = shape(tree);
        assertEquals("1, 2, 3, 4, 5, 7, 8, 9", tree.toString());
        assertEquals(before, shape(tree));
    }

    @Test
    void aNodeWithNoneOneOrTwoSidesCanBeRemoved() {
        GenericBinarySearchTree<Integer> tree = tree(5, 2, 8, 3, 7, 9);
        assertTrue(tree.remove(9));
        assertEquals("((- 2 3) 5 (7 8 -))", shape(tree));
        assertTrue(tree.remove(2));
        assertEquals("(3 5 (7 8 -))", shape(tree));
        assertTrue(tree.remove(5));
        assertEquals("(3 7 8)", shape(tree));
        assertTrue(tree.remove(7));
        assertTrue(tree.remove(8));
        assertTrue(tree.remove(3));
        assertNull(tree.root());
        assertEquals(0, tree.size());
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(59);
        TreeSet<Integer> expected = new TreeSet<>();
        GenericBinarySearchTree<Integer> tree = tree();
        for (int i = 0; i < 20_000; i++) {
            int key = random.nextInt(200);
            if (random.nextBoolean()) {
                assertEquals(expected.add(key), tree.insert(key));
            } else {
                assertEquals(expected.remove(key), tree.remove(key));
            }
            int probe = random.nextInt(200);
            assertEquals(expected.contains(probe), tree.contains(probe));
            assertEquals(expected.size(), tree.size());
            if (i % 50 == 0) {
                assertEquals(expected.toString(), "[" + tree + "]");
            }
        }
    }
}
