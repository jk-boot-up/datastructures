package com.jk.explore.ternarysearchtreerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;
import java.util.Set;
import java.util.StringJoiner;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class RecursiveTernarySearchTreeTest {

    private static RecursiveTernarySearchTree tree(String... words) {
        RecursiveTernarySearchTree tree = new RecursiveTernarySearchTree();
        for (String word : words) {
            assertTrue(tree.insert(word));
        }
        return tree;
    }

    @Test
    void anEmptyTreeHasNothing() {
        RecursiveTernarySearchTree tree = tree();
        assertFalse(tree.contains("a"));
        assertFalse(tree.contains(""));
        assertFalse(tree.remove("a"));
        assertEquals("", tree.startingWith(""));
        assertEquals("", tree.matching("?"));
        assertThrows(IllegalArgumentException.class, () -> tree.insert(""));
        assertThrows(IllegalArgumentException.class, () -> tree.insert("a?"));
    }

    @Test
    void aSmallerLetterGoesLeftAndALargerRight() {
        assertEquals("(a* b* c*)", RecursiveTernarySearchTreeDemo.shape(tree("b", "a", "c").root()));
        assertEquals("a>b*", RecursiveTernarySearchTreeDemo.shape(tree("ab").root()));
    }

    @Test
    void theBeginningOfAWordIsNotAWord() {
        RecursiveTernarySearchTree tree = tree("card");
        assertFalse(tree.contains("car"));
        assertTrue(tree.insert("car"));
        assertFalse(tree.insert("car"));
        assertEquals(2, tree.size());
        assertEquals(4, tree.nodes());
        assertEquals("car, card", tree.startingWith("car"));
        assertEquals("", tree.startingWith("cards"));
    }

    @Test
    void anyLettersAreAllowed() {
        RecursiveTernarySearchTree tree = tree("don't", "Zoë", "3rd");
        assertTrue(tree.contains("Zoë"));
        assertEquals("3rd, Zoë, don't", tree.startingWith(""));
    }

    @Test
    void aPatternMatchesWordsOfItsOwnLength() {
        RecursiveTernarySearchTree tree = tree("cat", "cot", "cart", "dot", "do", "ca");
        assertEquals("cat, cot", tree.matching("c?t"));
        assertEquals("cot, dot", tree.matching("?ot"));
        assertEquals("cat, cot, dot", tree.matching("???"));
        assertEquals("ca, do", tree.matching("??"));
        assertEquals("cart", tree.matching("cart"));
        assertEquals("", tree.matching("?"));
        assertEquals("", tree.matching(""));
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(101);
        TreeSet<String> expected = new TreeSet<>();
        RecursiveTernarySearchTree tree = tree();
        for (int i = 0; i < 20_000; i++) {
            String word = word(random, "abcd", 1);
            if (random.nextBoolean()) {
                assertEquals(expected.add(word), tree.insert(word));
            } else {
                assertEquals(expected.remove(word), tree.remove(word));
            }
            assertEquals(expected.size(), tree.size());
            if (i % 20 == 0) {
                String start = word(random, "abcd", 0);
                assertEquals(expected.contains(start), tree.contains(start));
                StringJoiner words = new StringJoiner(", ");
                expected.stream().filter(w -> w.startsWith(start)).forEach(words::add);
                assertEquals(words.toString(), tree.startingWith(start));
                String pattern = word(random, "abcd??", 1);
                StringJoiner fits = new StringJoiner(", ");
                expected.stream().filter(w -> w.matches(pattern.replace('?', '.'))).forEach(fits::add);
                assertEquals(fits.toString(), tree.matching(pattern));
                Set<String> beginnings = new HashSet<>();
                for (String w : expected) {
                    for (int j = 1; j <= w.length(); j++) {
                        beginnings.add(w.substring(0, j));
                    }
                }
                assertEquals(beginnings.size(), tree.nodes());
            }
        }
    }

    private static String word(Random random, String letters, int shortest) {
        StringBuilder word = new StringBuilder();
        for (int i = shortest + random.nextInt(4); i > 0; i--) {
            word.append(letters.charAt(random.nextInt(letters.length())));
        }
        return word.toString();
    }
}
