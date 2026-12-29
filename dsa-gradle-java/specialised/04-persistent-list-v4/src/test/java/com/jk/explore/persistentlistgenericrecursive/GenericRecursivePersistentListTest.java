package com.jk.explore.persistentlistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotSame;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursivePersistentListTest {

    private static GenericRecursivePersistentList<String> listOf(String letters) {
        GenericRecursivePersistentList<String> list = new GenericRecursivePersistentList<>();
        for (int i = letters.length() - 1; i >= 0; i--) {
            list = list.withFirst(letters.substring(i, i + 1));
        }
        return list;
    }

    private static String text(GenericRecursivePersistentList<String> list) {
        StringBuilder out = new StringBuilder();
        for (var node = list.head(); node != null; node = node.next()) {
            out.append(node.value());
        }
        assertEquals(list.size(), out.length());
        return out.toString();
    }

    @Test
    void everyChangeLeavesTheOldListAsItWas() {
        GenericRecursivePersistentList<String> list = listOf("abcd");
        assertEquals("xabcd", text(list.withFirst("x")));
        assertEquals("bcd", text(list.withoutFirst()));
        assertEquals("abxd", text(list.with(2, "x")));
        assertEquals("abxcd", text(list.withInserted(2, "x")));
        assertEquals("abcdx", text(list.withInserted(4, "x")));
        assertEquals("abd", text(list.without(2)));
        assertEquals("abc", text(list.without(3)));
        assertEquals("abcd", text(list));
        assertEquals("c", list.get(2));
    }

    @Test
    void allNodesBehindTheChangeAreShared() {
        GenericRecursivePersistentList<String> list = listOf("abcd");
        assertSame(list.head(), list.withFirst("x").head().next());
        assertSame(list.head().next().next(), list.with(1, "x").head().next().next());
        assertSame(list.head().next(), list.without(0).head());
        assertSame(list.head().next(), list.withInserted(1, "x").head().next().next());
        assertNotSame(list.head(), list.with(1, "x").head());
    }

    @Test
    void anEmptyListCanGrow() {
        GenericRecursivePersistentList<String> empty = new GenericRecursivePersistentList<>();
        assertThrows(IllegalStateException.class, empty::withoutFirst);
        assertThrows(IndexOutOfBoundsException.class, () -> empty.get(0));
        assertThrows(IndexOutOfBoundsException.class, () -> empty.without(0));
        assertEquals("a", text(empty.withInserted(0, "a")));
        assertEquals("", text(empty.withInserted(0, "a").without(0)));
    }

    @Test
    void placesOutsideAreRefused() {
        GenericRecursivePersistentList<String> list = listOf("abc");
        assertThrows(IndexOutOfBoundsException.class, () -> list.get(3));
        assertThrows(IndexOutOfBoundsException.class, () -> list.with(-1, "x"));
        assertThrows(IndexOutOfBoundsException.class, () -> list.withInserted(4, "x"));
    }

    @Test
    void everyEarlierListStaysRightInRandomWork() {
        Random random = new Random(94);
        List<GenericRecursivePersistentList<String>> lists = new ArrayList<>(List.of(listOf("")));
        List<String> expected = new ArrayList<>(List.of(""));
        for (int i = 0; i < 2000; i++) {
            int from = random.nextInt(lists.size());
            GenericRecursivePersistentList<String> list = lists.get(from);
            StringBuilder text = new StringBuilder(expected.get(from));
            String letter = String.valueOf((char) ('a' + random.nextInt(26)));
            int place = random.nextInt(list.size() + 1);
            if (place == list.size() || random.nextInt(3) == 0) {
                lists.add(list.withInserted(place, letter));
                expected.add(text.insert(place, letter).toString());
            } else if (random.nextInt(2) == 0) {
                lists.add(list.with(place, letter));
                expected.add(text.replace(place, place + 1, letter).toString());
            } else {
                lists.add(list.without(place));
                expected.add(text.deleteCharAt(place).toString());
            }
        }
        for (int i = 0; i < lists.size(); i++) {
            assertEquals(expected.get(i), text(lists.get(i)));
        }
    }
}
