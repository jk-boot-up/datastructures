package com.jk.explore.radixtreerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.StringJoiner;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class RecursiveRadixTreeTest {

    private static RecursiveRadixTree tree(String... words) {
        RecursiveRadixTree tree = new RecursiveRadixTree();
        for (String word : words) {
            assertTrue(tree.insert(word));
        }
        return tree;
    }

    private static String shape(RecursiveRadixTree tree) {
        return RecursiveRadixTreeDemo.shape(tree.root());
    }

    /** Checks that nodes side by side are in order, and that none could be joined with the one below. @return the number of nodes */
    private static int check(Node node, boolean top) {
        assertTrue(top || node.isWord() || node.below() != null && node.below().next() != null, "a node that is not needed");
        int nodes = 1;
        for (Node below = node.below(); below != null; below = below.next()) {
            assertFalse(below.piece().isEmpty());
            assertTrue(below.next() == null || below.piece().charAt(0) < below.next().piece().charAt(0));
            nodes += check(below, false);
        }
        return nodes;
    }

    @Test
    void anEmptyTreeHasNothing() {
        RecursiveRadixTree tree = tree();
        assertFalse(tree.contains("a"));
        assertFalse(tree.contains(""));
        assertFalse(tree.remove("a"));
        assertFalse(tree.remove(""));
        assertEquals("", tree.suggest("", 10));
        assertThrows(IllegalArgumentException.class, () -> tree.insert(""));
        assertEquals(1, tree.nodes());
    }

    @Test
    void aPieceIsCutWhereAWordLeavesIt() {
        RecursiveRadixTree tree = tree("card");
        assertEquals("(card*)", shape(tree));
        assertTrue(tree.insert("care"));
        assertEquals("(car(d* e*))", shape(tree));
        assertFalse(tree.contains("car"));
        assertTrue(tree.insert("car"));
        assertEquals("(car*(d* e*))", shape(tree));
        assertFalse(tree.insert("car"));
        assertTrue(tree.insert("cards"));
        assertEquals("(car*(d*(s*) e*))", shape(tree));
        assertEquals(4, tree.size());
    }

    @Test
    void piecesAreJoinedAgain() {
        RecursiveRadixTree tree = tree("car", "card", "care");
        assertTrue(tree.remove("car"));
        assertEquals("(car(d* e*))", shape(tree));
        assertTrue(tree.remove("card"));
        assertEquals("(care*)", shape(tree));
        assertTrue(tree.remove("care"));
        assertEquals("", shape(tree));
        assertEquals(1, tree.nodes());
    }

    @Test
    void suggestionsMayStartInTheMiddleOfAPiece() {
        RecursiveRadixTree tree = tree("tea", "ten", "to", "a", "tent", "inn");
        assertEquals("a, inn, tea, ten, tent, to", tree.suggest("", 100));
        assertEquals("inn", tree.suggest("i", 5));
        assertEquals("tea, ten", tree.suggest("te", 2));
        assertEquals("tent", tree.suggest("tent", 5));
        assertEquals("", tree.suggest("tents", 5));
        assertEquals("", tree.suggest("ip", 5));
        assertEquals("", tree.suggest("te", 0));
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(97);
        TreeSet<String> expected = new TreeSet<>();
        RecursiveRadixTree tree = tree();
        for (int i = 0; i < 20_000; i++) {
            String word = word(random, 1);
            if (random.nextBoolean()) {
                assertEquals(expected.add(word), tree.insert(word));
            } else {
                assertEquals(expected.remove(word), tree.remove(word));
            }
            assertEquals(expected.size(), tree.size());
            if (i % 20 == 0) {
                String start = word(random, 0);
                assertEquals(expected.contains(start), tree.contains(start));
                StringJoiner words = new StringJoiner(", ");
                expected.stream().filter(w -> w.startsWith(start)).limit(5).forEach(words::add);
                assertEquals(words.toString(), tree.suggest(start, 5));
                assertEquals(tree.nodes(), check(tree.root(), true));
            }
        }
    }

    private static String word(Random random, int shortest) {
        StringBuilder word = new StringBuilder();
        for (int i = shortest + random.nextInt(5); i > 0; i--) {
            word.append((char) ('a' + random.nextInt(3)));
        }
        return word.toString();
    }
}
