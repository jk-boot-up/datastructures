package com.jk.explore.suffixarray;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class SuffixArrayTest {

    @Test
    void theEndingsOfBananaAreSorted() {
        SuffixArray endings = new SuffixArray("banana");
        String[] expected = {"a", "ana", "anana", "banana", "na", "nana"};
        for (int i = 0; i < 6; i++) {
            assertEquals(expected[i], endings.ending(i));
        }
        assertArrayEquals(new int[] {3, 1}, endings.find("an"));
        assertEquals("ana", endings.longestRepeated());
    }

    @Test
    void anEmptyTextHasNoEndings() {
        SuffixArray endings = new SuffixArray("");
        assertEquals(0, endings.size());
        assertEquals(0, endings.count("a"));
        assertEquals("", endings.longestRepeated());
    }

    @Test
    void phrasesThatAreNotThereAreNotFound() {
        SuffixArray endings = new SuffixArray("abc");
        assertEquals(0, endings.count("abcd"));
        assertEquals(0, endings.count("ac"));
        assertEquals(0, endings.find("z").length);
        assertEquals(1, endings.count("abc"));
        assertEquals(3, endings.count(""));
        assertEquals("", endings.longestRepeated());
    }

    @Test
    void aTextOfOneLetterAgainAndAgain() {
        SuffixArray endings = new SuffixArray("a".repeat(300));
        assertEquals(299, endings.start(0));
        assertEquals(298, endings.count("aaa"));
        assertEquals(299, endings.longestRepeated().length());
    }

    @Test
    void itFindsWhatReadingTheTextFinds() {
        Random random = new Random(85);
        for (int round = 0; round < 300; round++) {
            StringBuilder made = new StringBuilder();
            for (int i = 1 + random.nextInt(80); i > 0; i--) {
                made.append((char) ('a' + random.nextInt(3)));
            }
            String text = made.toString();
            SuffixArray endings = new SuffixArray(text);
            for (int rank = 1; rank < text.length(); rank++) {
                assertTrue(endings.ending(rank - 1).compareTo(endings.ending(rank)) < 0);
            }
            int at = random.nextInt(text.length());
            String phrase = text.substring(at, at + random.nextInt(Math.min(5, text.length() - at)) + 1) + (random.nextInt(4) == 0 ? "b" : "");
            List<Integer> expected = new ArrayList<>();
            for (int i = text.indexOf(phrase); i >= 0; i = text.indexOf(phrase, i + 1)) {
                expected.add(i);
            }
            int[] found = endings.find(phrase);
            Arrays.sort(found);
            assertArrayEquals(expected.stream().mapToInt(i -> i).toArray(), found);
            assertEquals(expected.size(), endings.count(phrase));
        }
    }
}
