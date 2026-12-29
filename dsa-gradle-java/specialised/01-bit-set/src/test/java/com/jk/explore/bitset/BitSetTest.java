package com.jk.explore.bitset;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import java.util.TreeSet;

import org.junit.jupiter.api.Test;

class BitSetTest {

    @Test
    void bitsGoOnAndOff() {
        BitSet set = new BitSet(130);
        for (int i : new int[] {0, 63, 64, 127, 128, 129}) {
            assertFalse(set.contains(i));
            set.add(i);
            set.add(i);
            assertTrue(set.contains(i));
        }
        assertEquals(6, set.count());
        set.remove(64);
        set.remove(64);
        assertFalse(set.contains(64));
        assertTrue(set.contains(63));
        assertEquals(5, set.count());
    }

    @Test
    void numbersOutsideAreRefused() {
        BitSet set = new BitSet(10);
        assertThrows(IndexOutOfBoundsException.class, () -> set.add(10));
        assertThrows(IndexOutOfBoundsException.class, () -> set.contains(-1));
        assertThrows(IllegalArgumentException.class, () -> set.addAll(new BitSet(11)));
        assertThrows(IllegalArgumentException.class, () -> new BitSet(-1));
    }

    @Test
    void aFullSetHasNoFreeNumber() {
        for (int size : new int[] {0, 1, 63, 64, 65, 128}) {
            BitSet set = new BitSet(size);
            assertEquals(size == 0 ? -1 : 0, set.nextFree(0));
            assertEquals(size < 2 ? -1 : 0, set.firstFreePair());
            for (int i = 0; i < size; i++) {
                set.add(i);
            }
            assertEquals(-1, set.nextFree(0));
            assertEquals(-1, set.firstFreePair());
            assertEquals(size, set.count());
        }
    }

    @Test
    void aPairIsFoundAcrossTwoWords() {
        BitSet set = new BitSet(128);
        for (int i = 0; i < 128; i++) {
            if (i != 10 && i != 63 && i != 64) {
                set.add(i);
            }
        }
        assertEquals(10, set.nextFree(0));
        assertEquals(63, set.nextFree(11));
        assertEquals(63, set.firstFreePair());
    }

    @Test
    void itAgreesWithATreeSetOnRandomWork() {
        Random random = new Random(91);
        for (int round = 0; round < 100; round++) {
            int size = 1 + random.nextInt(300);
            BitSet[] sets = {new BitSet(size), new BitSet(size)};
            List<TreeSet<Integer>> expected = List.of(new TreeSet<>(), new TreeSet<>());
            for (int i = 0; i < 2 * size; i++) {
                int which = random.nextInt(2);
                int number = random.nextInt(size);
                if (random.nextInt(4) > 0) {
                    sets[which].add(number);
                    expected.get(which).add(number);
                } else {
                    sets[which].remove(number);
                    expected.get(which).remove(number);
                }
            }
            if (round % 2 == 0) {
                sets[0].addAll(sets[1]);
                expected.get(0).addAll(expected.get(1));
            } else {
                sets[0].keepCommon(sets[1]);
                expected.get(0).retainAll(expected.get(1));
            }
            assertEquals(expected.get(0).size(), sets[0].count());
            int free = -1;
            int pair = -1;
            for (int i = size - 1; i >= 0; i--) {
                assertEquals(expected.get(0).contains(i), sets[0].contains(i));
                if (!expected.get(0).contains(i)) {
                    pair = free == i + 1 ? i : pair;
                    free = i;
                }
                assertEquals(free, sets[0].nextFree(i));
            }
            assertEquals(pair, sets[0].firstFreePair());
        }
    }
}
