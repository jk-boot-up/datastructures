package com.jk.explore.skiplistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import java.util.TreeMap;

import org.junit.jupiter.api.Test;

class GenericRecursiveSkipListTest {

    private static GenericRecursiveSkipList<Integer, String> list(int seed) {
        return new GenericRecursiveSkipList<>(Coin.seeded(seed));
    }

    @Test
    void anEmptyListFindsNothing() {
        GenericRecursiveSkipList<Integer, String> list = list(1);
        assertNull(list.find(5));
        assertFalse(list.remove(5));
        assertEquals(0, list.size());
        assertEquals(1, list.levels());
    }

    @Test
    void keysAreKeptInOrderWhateverTheInsertOrder() {
        GenericRecursiveSkipList<Integer, String> list = list(7);
        list.insert(30, "C");
        list.insert(10, "A");
        list.insert(20, "B");
        assertTrue(list.describe().endsWith("level 1: A B C"));
        assertEquals("B", list.find(20));
    }

    @Test
    void theRegularLineFindsMardenInThreeStepsAndThePlainOneInThirteen() {
        var express = GenericRecursiveSkipListDemo.line(true);
        assertEquals(4, express.levels());
        assertEquals(30, express.pointers());
        assertTrue(express.describe().startsWith("level 4: Hailey Pinner"));
        assertEquals("Marden", String.valueOf(express.find(57)));
        assertEquals(3, express.steps().steps());
        var stopping = GenericRecursiveSkipListDemo.line(false);
        stopping.find(57);
        assertEquals(13, stopping.steps().steps());
    }

    @Test
    void insertingSetsTwoPointersPerLevelAndCanAddLevels() {
        GenericRecursiveSkipList<Integer, String> list = list(1);
        list.insertWithLevel(1, "a", 1);
        list.steps().reset();
        list.insertWithLevel(2, "b", 6);
        assertEquals(12, list.steps().pointerChanges());
        assertEquals(6, list.levels());
        assertEquals("level 1: a b", list.describe().split("\n")[5]);
    }

    @Test
    void aRefusedDuplicateChangesNothing() {
        GenericRecursiveSkipList<Integer, String> list = list(1);
        list.insertWithLevel(1, "a", 1);
        String before = list.describe();
        assertThrows(IllegalArgumentException.class, () -> list.insertWithLevel(1, "again", 5));
        assertEquals(before, list.describe());
        assertEquals(1, list.size());
        assertEquals("a", list.find(1));
    }

    @Test
    void removingUnlinksEveryLevelAndLowersTheList() {
        GenericRecursiveSkipList<Integer, String> list = list(1);
        list.insertWithLevel(1, "a", 1);
        list.insertWithLevel(2, "b", 4);
        list.insertWithLevel(3, "c", 2);
        list.steps().reset();
        assertTrue(list.remove(2));
        assertEquals(4, list.steps().pointerChanges());
        assertEquals(2, list.levels());
        assertEquals("level 2: c\nlevel 1: a c", list.describe());
        assertFalse(list.remove(2));
        assertEquals(2, list.size());
    }

    @Test
    void itBehavesLikeATreeMapOnRandomWork() {
        Random random = new Random(31);
        TreeMap<Integer, String> expected = new TreeMap<>();
        GenericRecursiveSkipList<Integer, String> list = list(5);
        for (int i = 0; i < 20_000; i++) {
            int key = random.nextInt(300);
            if (random.nextBoolean()) {
                if (!expected.containsKey(key)) {
                    list.insert(key, "v" + i);
                    expected.put(key, "v" + i);
                }
            } else {
                assertEquals(expected.remove(key) != null, list.remove(key));
            }
            int probe = random.nextInt(300);
            assertEquals(expected.get(probe), list.find(probe));
            assertEquals(expected.size(), list.size());
        }
        String[] levels = list.describe().split("\n");
        assertEquals("level 1: " + String.join(" ", expected.values()), levels[levels.length - 1]);
    }

    @Test
    void aFairCoinIsFairAndRepeatable() {
        Coin a = Coin.seeded(2026);
        Coin b = Coin.seeded(2026);
        int heads = 0;
        for (int i = 0; i < 10_000; i++) {
            boolean toss = a.heads();
            assertEquals(toss, b.heads());
            heads += toss ? 1 : 0;
        }
        assertTrue(heads > 4_800 && heads < 5_200, "heads: " + heads);
    }

    @Test
    void anUnluckyCoinBuildsAPlainList() {
        GenericRecursiveSkipList<Integer, String> list = new GenericRecursiveSkipList<>(Coin.alwaysTails());
        for (int i = 0; i < 20; i++) {
            list.insert(i, "s" + i);
        }
        assertEquals(1, list.levels());
        assertEquals(20, list.pointers());
    }
}
