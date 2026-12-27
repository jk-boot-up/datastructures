package com.jk.explore.splaytreegenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class GenericRecursiveSplayTreeTest {

    private static GenericRecursiveSplayTree<String> tree(String keys) {
        GenericRecursiveSplayTree<String> tree = new GenericRecursiveSplayTree<>();
        for (String key : keys.split("")) {
            assertTrue(tree.insert(key));
        }
        return tree;
    }

    private static String shape(GenericRecursiveSplayTree<String> tree) {
        return GenericRecursiveSplayTreeDemo.shape(tree.root());
    }

    @Test
    void anEmptyTreeHasNothing() {
        GenericRecursiveSplayTree<String> tree = new GenericRecursiveSplayTree<>();
        assertFalse(tree.contains("a"));
        assertFalse(tree.remove("a"));
        assertEquals("", tree.toString());
        assertNull(tree.root());
    }

    @Test
    void theKeySoughtComesToTheTop() {
        GenericRecursiveSplayTree<String> tree = tree("abcdefg");
        for (String key : "dagcbfe".split("")) {
            assertTrue(tree.contains(key));
            assertEquals(key, tree.root().key());
            assertEquals("a, b, c, d, e, f, g", tree.toString());
        }
    }

    @Test
    void twoTurnsTheSameWayStartAtTheTop() {
        GenericRecursiveSplayTree<String> tree = tree("abc");
        assertEquals("((a b -) c -)", shape(tree));
        tree.contains("a");
        assertEquals("(- a (- b c))", shape(tree));
    }

    @Test
    void aNeighbourComesUpWhenTheKeyIsNotThere() {
        GenericRecursiveSplayTree<String> tree = tree("aceg");
        assertFalse(tree.contains("d"));
        assertTrue(List.of("c", "e").contains(tree.root().key()));
        assertFalse(tree.contains("z"));
        assertEquals("g", tree.root().key());
    }

    @Test
    void aKeyIsKeptOnce() {
        GenericRecursiveSplayTree<String> tree = tree("bac");
        assertFalse(tree.insert("a"));
        assertEquals(3, tree.size());
        assertEquals("a, b, c", tree.toString());
    }

    @Test
    void keysCanBeRemovedFromTheEndsAndTheMiddle() {
        GenericRecursiveSplayTree<String> tree = tree("abcde");
        assertTrue(tree.remove("a"));
        assertTrue(tree.remove("e"));
        assertTrue(tree.remove("c"));
        assertFalse(tree.remove("c"));
        assertEquals("b, d", tree.toString());
        assertTrue(tree.remove("d"));
        assertTrue(tree.remove("b"));
        assertNull(tree.root());
        assertEquals(0, tree.size());
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(71);
        TreeSet<String> expected = new TreeSet<>();
        GenericRecursiveSplayTree<String> tree = new GenericRecursiveSplayTree<>();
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
            if (i % 50 == 0) {
                assertEquals(expected.toString(), "[" + tree + "]");
            }
        }
    }
}
