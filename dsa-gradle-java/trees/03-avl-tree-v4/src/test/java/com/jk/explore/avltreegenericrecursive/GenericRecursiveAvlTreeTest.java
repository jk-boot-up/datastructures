package com.jk.explore.avltreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericRecursiveAvlTreeTest {

    private static GenericRecursiveAvlTree<Integer> tree(int... keys) {
        GenericRecursiveAvlTree<Integer> tree = new GenericRecursiveAvlTree<>();
        for (int key : keys) {
            assertTrue(tree.insert(key));
        }
        return tree;
    }

    private static String shape(GenericRecursiveAvlTree<Integer> tree) {
        return GenericRecursiveAvlTreeDemo.shape(tree.root());
    }

    /** Checks every height and every balance. @return the number of rows */
    private static int check(Node<Integer> node) {
        if (node == null) {
            return 0;
        }
        int left = check(node.left());
        int right = check(node.right());
        assertTrue(Math.abs(left - right) <= 1, "one side is two rows higher");
        assertEquals(1 + Math.max(left, right), node.height());
        return node.height();
    }

    @Test
    void anEmptyTreeHasNothing() {
        GenericRecursiveAvlTree<Integer> tree = tree();
        assertFalse(tree.contains(1));
        assertFalse(tree.remove(1));
        assertEquals("", tree.toString());
        assertEquals(0, tree.height());
    }

    @Test
    void theFourWaysToBecomeUnevenAllEndTheSame() {
        assertEquals("(1 2 3)", shape(tree(1, 2, 3)));
        assertEquals("(1 2 3)", shape(tree(3, 2, 1)));
        assertEquals("(1 2 3)", shape(tree(1, 3, 2)));
        assertEquals("(1 2 3)", shape(tree(3, 1, 2)));
    }

    @Test
    void aKeyIsKeptOnce() {
        GenericRecursiveAvlTree<Integer> tree = tree(5, 2, 8);
        assertFalse(tree.insert(2));
        assertEquals(3, tree.size());
        assertEquals("2, 5, 8", tree.toString());
    }

    @Test
    void removingCanTurnThePathToo() {
        GenericRecursiveAvlTree<Integer> tree = tree(4, 2, 6, 5, 7);
        assertTrue(tree.remove(2));
        assertEquals("((- 4 5) 6 7)", shape(tree));
        assertTrue(tree.remove(6));
        check(tree.root());
        assertEquals("4, 5, 7", tree.toString());
    }

    @Test
    void sortedKeysMakeALowTree() {
        GenericRecursiveAvlTree<Integer> tree = tree();
        for (int i = 0; i < 100_000; i++) {
            tree.insert(i);
        }
        assertEquals(17, check(tree.root()));
    }

    @Test
    void itBehavesLikeATreeSetAndStaysEvenOnRandomWork() {
        Random random = new Random(61);
        TreeSet<Integer> expected = new TreeSet<>();
        GenericRecursiveAvlTree<Integer> tree = tree();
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
            if (i % 20 == 0) {
                check(tree.root());
                assertEquals(expected.toString(), "[" + tree + "]");
            }
        }
    }
}
