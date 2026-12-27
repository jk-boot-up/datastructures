package com.jk.explore.redblacktreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericRecursiveRedBlackTreeTest {

    private static GenericRecursiveRedBlackTree<String> tree(String keys) {
        GenericRecursiveRedBlackTree<String> tree = new GenericRecursiveRedBlackTree<>();
        for (String key : keys.split("")) {
            assertTrue(tree.insert(key));
        }
        return tree;
    }

    private static String shape(GenericRecursiveRedBlackTree<String> tree) {
        return GenericRecursiveRedBlackTreeDemo.shape(tree.root());
    }

    /** Checks both rules. @return the number of black nodes on every way down */
    private static int check(Node<String> node) {
        if (node == null) {
            return 0;
        }
        if (node.isRed()) {
            assertFalse(node.left() != null && node.left().isRed(), "two reds in a row");
            assertFalse(node.right() != null && node.right().isRed(), "two reds in a row");
        }
        int left = check(node.left());
        assertEquals(left, check(node.right()), "black nodes on the two sides");
        return left + (node.isRed() ? 0 : 1);
    }

    @Test
    void anEmptyTreeHasNothing() {
        GenericRecursiveRedBlackTree<String> tree = new GenericRecursiveRedBlackTree<>();
        assertFalse(tree.contains("a"));
        assertFalse(tree.remove("a"));
        assertEquals("", tree.toString());
        assertNull(tree.root());
    }

    @Test
    void theFourWaysToHaveTwoRedsAllEndTheSame() {
        assertEquals("(a* b c*)", shape(tree("abc")));
        assertEquals("(a* b c*)", shape(tree("cba")));
        assertEquals("(a* b c*)", shape(tree("acb")));
        assertEquals("(a* b c*)", shape(tree("cab")));
    }

    @Test
    void redsOnBothSidesOnlyChangeColour() {
        assertEquals("(a b (- c d*))", shape(tree("abcd")));
    }

    @Test
    void aKeyIsKeptOnce() {
        GenericRecursiveRedBlackTree<String> tree = tree("bac");
        assertFalse(tree.insert("a"));
        assertEquals(3, tree.size());
        assertEquals("a, b, c", tree.toString());
    }

    @Test
    void theLastKeyCanBeRemoved() {
        GenericRecursiveRedBlackTree<String> tree = tree("a");
        assertTrue(tree.remove("a"));
        assertNull(tree.root());
        assertEquals(0, tree.size());
    }

    @Test
    void everyKeyCanBeRemovedFromEveryTreeOfAFewKeys() {
        String letters = "abcdefghijklmnop";
        for (int n = 1; n <= letters.length(); n++) {
            for (int gone = 0; gone < n; gone++) {
                for (boolean backwards : new boolean[] {false, true}) {
                    String keys = letters.substring(0, n);
                    GenericRecursiveRedBlackTree<String> tree = tree(backwards ? new StringBuilder(keys).reverse().toString() : keys);
                    assertTrue(tree.remove(letters.substring(gone, gone + 1)));
                    check(tree.root());
                    assertEquals(n - 1, tree.size());
                }
            }
        }
    }

    @Test
    void itBehavesLikeATreeSetAndKeepsTheRulesOnRandomWork() {
        Random random = new Random(67);
        TreeSet<String> expected = new TreeSet<>();
        GenericRecursiveRedBlackTree<String> tree = new GenericRecursiveRedBlackTree<>();
        for (int i = 0; i < 20_000; i++) {
            String key = "" + random.nextInt(300);
            if (random.nextBoolean()) {
                assertEquals(expected.add(key), tree.insert(key));
            } else {
                assertEquals(expected.remove(key), tree.remove(key));
            }
            String probe = "" + random.nextInt(300);
            assertEquals(expected.contains(probe), tree.contains(probe));
            assertEquals(expected.size(), tree.size());
            assertFalse(tree.root() != null && tree.root().isRed());
            if (i % 20 == 0) {
                check(tree.root());
                assertEquals(expected.toString(), "[" + tree + "]");
            }
        }
    }
}
