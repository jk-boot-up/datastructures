package com.jk.explore.invertedindex;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import java.util.TreeMap;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class InvertedIndexTest {

    private static int[] pages(InvertedIndex index, String word) {
        Entry entry = index.find(word);
        int[] pages = new int[entry == null ? 0 : entry.count()];
        for (int i = 0; i < pages.length; i++) {
            pages[i] = entry.page(i);
        }
        return pages;
    }

    @Test
    void anEmptyIndexKnowsNothing() {
        InvertedIndex index = new InvertedIndex();
        assertNull(index.find("a"));
        assertEquals(0, index.pagesWithBoth("a", "b").length);
        assertEquals(0, index.sorted().length);
        assertEquals(1, index.addPage(""));
        assertEquals(1, index.addPage(" ... ") - 1);
        assertEquals(0, index.words());
    }

    @Test
    void wordsAreSplitAtEverythingElse() {
        InvertedIndex index = new InvertedIndex();
        index.addPage("Red, GREEN;blue--red!Green");
        assertEquals(3, index.words());
        assertArrayEquals(new int[] {1}, pages(index, "red"));
        assertArrayEquals(new int[] {1}, pages(index, "green"));
        assertNull(index.find("Red"));
    }

    @Test
    void theListsAreSortedAndHaveEachPageOnce() {
        InvertedIndex index = new InvertedIndex();
        index.addPage("sun sea");
        index.addPage("sea sea");
        index.addPage("sand");
        index.addPage("sea sun sea");
        assertArrayEquals(new int[] {1, 2, 4}, pages(index, "sea"));
        assertArrayEquals(new int[] {1, 4}, index.pagesWithBoth("sun", "sea"));
        assertArrayEquals(new int[] {1, 2, 4}, index.pagesWithBoth("sea", "sea"));
        assertArrayEquals(new int[0], index.pagesWithBoth("sand", "sea"));
        assertEquals("sand", index.sorted()[0].word());
        assertEquals("sun", index.sorted()[2].word());
    }

    @Test
    void itAgreesWithATreeMapOnRandomBooks() {
        Random random = new Random(86);
        InvertedIndex index = new InvertedIndex();
        TreeMap<String, TreeSet<Integer>> expected = new TreeMap<>();
        for (int page = 1; page <= 500; page++) {
            StringBuilder text = new StringBuilder();
            for (int k = random.nextInt(20); k > 0; k--) {
                String word = Integer.toString(random.nextInt(600), 26).replaceAll("[0-9]", "z");
                text.append(word).append(k % 3 == 0 ? ", " : " ");
                expected.computeIfAbsent(word, w -> new TreeSet<>()).add(page);
            }
            assertEquals(page, index.addPage(text.toString()));
        }
        assertEquals(expected.size(), index.words());
        int i = 0;
        List<String> words = new ArrayList<>(expected.keySet());
        for (Entry entry : index.sorted()) {
            assertEquals(words.get(i++), entry.word());
            assertArrayEquals(expected.get(entry.word()).stream().mapToInt(p -> p).toArray(), pages(index, entry.word()));
            String other = words.get(random.nextInt(words.size()));
            TreeSet<Integer> both = new TreeSet<>(expected.get(entry.word()));
            both.retainAll(expected.get(other));
            assertArrayEquals(both.stream().mapToInt(p -> p).toArray(), index.pagesWithBoth(entry.word(), other));
        }
    }
}
