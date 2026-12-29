package com.jk.explore.bloomfiltergeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import org.junit.jupiter.api.Test;

class GenericBloomFilterTest {

    @Test
    void anEmptyFilterHasSeenNothing() {
        GenericBloomFilter<String> filter = new GenericBloomFilter<>(100, 3);
        assertFalse(filter.mightContain("a"));
        assertFalse(filter.mightContain(""));
        assertEquals(100, filter.size());
    }

    @Test
    void whatWasAddedIsAlwaysFound() {
        GenericBloomFilter<String> filter = new GenericBloomFilter<>(64, 4);
        for (int i = 0; i < 1000; i++) {
            filter.add("x" + i);
            assertTrue(filter.mightContain("x" + i));
        }
        for (int i = 0; i < 1000; i++) {
            assertTrue(filter.mightContain("x" + i));
        }
    }

    @Test
    void onlyThePlacesOfTheElementAreTurnedOn() {
        GenericBloomFilter<String> filter = new GenericBloomFilter<>(1000, 5);
        filter.add("sea");
        for (int i = 0; i < 1000; i++) {
            boolean mine = false;
            for (int k = 0; k < 5; k++) {
                mine |= filter.place("sea", k) == i;
            }
            assertEquals(mine, filter.isOn(i));
        }
    }

    @Test
    void wrongAnswersAreRare() {
        GenericBloomFilter<String> filter = new GenericBloomFilter<>(20_000, 7);
        for (int i = 0; i < 2000; i++) {
            filter.add("in" + i);
        }
        int wrong = 0;
        for (int i = 0; i < 20_000; i++) {
            wrong += filter.mightContain("out" + i) ? 1 : 0;
        }
        assertTrue(wrong > 0 && wrong < 400, "wrong: " + wrong);
    }

    @Test
    void aFilterWithoutBitsIsRefused() {
        assertThrows(IllegalArgumentException.class, () -> new GenericBloomFilter<>(0, 3));
        assertThrows(IllegalArgumentException.class, () -> new GenericBloomFilter<>(8, 0));
    }
}
