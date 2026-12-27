package com.jk.explore.btreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericRecursiveBTreeTest {

    private static GenericRecursiveBTree<Integer> tree(int most, int... keys) {
        GenericRecursiveBTree<Integer> tree = new GenericRecursiveBTree<>(most);
        for (int key : keys) {
            assertTrue(tree.insert(key));
        }
        return tree;
    }

    private static String shape(GenericRecursiveBTree<Integer> tree) {
        return GenericRecursiveBTreeDemo.shape(tree.root());
    }

    /** Checks how full each node is and that the lowest nodes are all in one row. @return the number of rows */
    private static int check(Node<Integer> node, int fewest, boolean top) {
        assertTrue(top || node.count() >= fewest, "too few keys in a node");
        if (node.isLeaf()) {
            return 1;
        }
        int rows = check(node.below(0), fewest, false);
        for (int i = 1; i <= node.count(); i++) {
            assertEquals(rows, check(node.below(i), fewest, false));
        }
        return rows + 1;
    }

    @Test
    void anEmptyTreeHasNothing() {
        GenericRecursiveBTree<Integer> tree = tree(3);
        assertFalse(tree.contains(1));
        assertFalse(tree.remove(1));
        assertEquals("", tree.toString());
        assertEquals(1, tree.height());
    }

    @Test
    void aNodeHoldsAnOddNumberOfKeys() {
        assertThrows(IllegalArgumentException.class, () -> new GenericRecursiveBTree<>(1));
        assertThrows(IllegalArgumentException.class, () -> new GenericRecursiveBTree<>(4));
    }

    @Test
    void theMiddleKeyOfAFullNodeGoesUp() {
        GenericRecursiveBTree<Integer> tree = tree(3, 1, 2, 3);
        assertEquals("[1 2 3]", shape(tree));
        assertTrue(tree.insert(4));
        assertEquals("([1] 2 [3 4])", shape(tree));
        assertEquals("1, 2, 3, 4", tree.toString());
    }

    @Test
    void aKeyIsKeptOnceEvenWhenASplitMovesIt() {
        GenericRecursiveBTree<Integer> tree = tree(3, 1, 2, 3);
        assertFalse(tree.insert(2));
        assertFalse(tree.insert(1));
        assertEquals(3, tree.size());
        assertEquals("1, 2, 3", tree.toString());
    }

    @Test
    void aNeighbourLendsAKey() {
        GenericRecursiveBTree<Integer> tree = tree(3, 1, 2, 3, 4);
        assertTrue(tree.remove(1));
        assertEquals("([2] 3 [4])", shape(tree));
        assertTrue(tree.remove(4));
        assertEquals("[2 3]", shape(tree));
    }

    @Test
    void itBehavesLikeATreeSetForNodesOfEverySize() {
        for (int most = 3; most <= 11; most += 2) {
            Random random = new Random(most);
            TreeSet<Integer> expected = new TreeSet<>();
            GenericRecursiveBTree<Integer> tree = tree(most);
            for (int i = 0; i < 10_000; i++) {
                int key = random.nextInt(300);
                if (random.nextInt(100) < (i / 1000 % 2 == 0 ? 70 : 30)) {
                    assertEquals(expected.add(key), tree.insert(key));
                } else {
                    assertEquals(expected.remove(key), tree.remove(key));
                }
                int probe = random.nextInt(300);
                assertEquals(expected.contains(probe), tree.contains(probe));
                assertEquals(expected.size(), tree.size());
                if (i % 20 == 0) {
                    assertEquals(tree.height(), check(tree.root(), most / 2, true));
                    assertEquals(expected.toString(), "[" + tree + "]");
                }
            }
        }
    }
}
