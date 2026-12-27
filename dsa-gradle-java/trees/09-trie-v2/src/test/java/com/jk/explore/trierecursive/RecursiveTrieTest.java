package com.jk.explore.trierecursive;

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

class RecursiveTrieTest {

    private static RecursiveTrie trie(String... words) {
        RecursiveTrie trie = new RecursiveTrie();
        for (String word : words) {
            assertTrue(trie.insert(word));
        }
        return trie;
    }

    @Test
    void anEmptyTrieHasNothing() {
        RecursiveTrie trie = trie();
        assertFalse(trie.contains("a"));
        assertFalse(trie.contains(""));
        assertFalse(trie.remove("a"));
        assertEquals("", trie.suggest("", 10));
        assertEquals(1, trie.nodes());
    }

    @Test
    void theBeginningOfAWordIsNotAWord() {
        RecursiveTrie trie = trie("card");
        assertFalse(trie.contains("car"));
        assertFalse(trie.contains("cards"));
        assertTrue(trie.insert("car"));
        assertTrue(trie.contains("car"));
        assertFalse(trie.insert("car"));
        assertEquals(2, trie.size());
        assertEquals(5, trie.nodes());
    }

    @Test
    void onlyTheLettersAToZAreAllowed() {
        RecursiveTrie trie = trie();
        assertThrows(IllegalArgumentException.class, () -> trie.insert(""));
        assertThrows(IllegalArgumentException.class, () -> trie.insert("Hello"));
        assertThrows(IllegalArgumentException.class, () -> trie.insert("no way"));
        assertFalse(trie.contains("Hello"));
        assertEquals("", trie.suggest("H", 5));
        assertEquals(1, trie.nodes());
    }

    @Test
    void suggestionsAreInOrderAndLimited() {
        RecursiveTrie trie = trie("tea", "ten", "to", "a", "tent", "inn");
        assertEquals("a, inn, tea, ten, tent, to", trie.suggest("", 100));
        assertEquals("tea, ten, tent", trie.suggest("te", 100));
        assertEquals("tea, ten", trie.suggest("te", 2));
        assertEquals("tent", trie.suggest("tent", 5));
        assertEquals("", trie.suggest("tents", 5));
        assertEquals("", trie.suggest("te", 0));
    }

    @Test
    void removingAWordKeepsWhatOthersNeed() {
        RecursiveTrie trie = trie("car", "card", "care", "dog");
        assertTrue(trie.remove("car"));
        assertFalse(trie.contains("car"));
        assertEquals("card, care, dog", trie.suggest("", 10));
        assertTrue(trie.remove("card"));
        assertTrue(trie.remove("care"));
        assertEquals(4, trie.nodes());
        assertTrue(trie.remove("dog"));
        assertEquals(1, trie.nodes());
        assertEquals(0, trie.size());
    }

    @Test
    void itBehavesLikeATreeSetOnRandomWork() {
        Random random = new Random(89);
        TreeSet<String> expected = new TreeSet<>();
        RecursiveTrie trie = trie();
        for (int i = 0; i < 20_000; i++) {
            String word = word(random, 1);
            if (random.nextBoolean()) {
                assertEquals(expected.add(word), trie.insert(word));
            } else {
                assertEquals(expected.remove(word), trie.remove(word));
            }
            assertEquals(expected.size(), trie.size());
            if (i % 50 == 0) {
                String start = word(random, 0);
                assertEquals(expected.contains(start), trie.contains(start));
                StringJoiner words = new StringJoiner(", ");
                expected.stream().filter(w -> w.startsWith(start)).limit(5).forEach(words::add);
                assertEquals(words.toString(), trie.suggest(start, 5));
                Set<String> beginnings = new HashSet<>();
                for (String w : expected) {
                    for (int j = 1; j <= w.length(); j++) {
                        beginnings.add(w.substring(0, j));
                    }
                }
                assertEquals(1 + beginnings.size(), trie.nodes());
            }
        }
    }

    private static String word(Random random, int shortest) {
        StringBuilder word = new StringBuilder();
        for (int i = shortest + random.nextInt(4); i > 0; i--) {
            word.append((char) ('a' + random.nextInt(4)));
        }
        return word.toString();
    }
}
