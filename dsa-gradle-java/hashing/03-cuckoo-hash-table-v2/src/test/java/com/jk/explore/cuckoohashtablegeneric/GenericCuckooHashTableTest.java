package com.jk.explore.cuckoohashtablegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashMap;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericCuckooHashTableTest {

    @Test
    void anEmptyTableHasNothing() {
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        assertNull(table.get("a"));
        assertNull(table.remove("a"));
        assertEquals(0, table.size());
    }

    @Test
    void puttingTheSameKeyAgainReplacesTheValue() {
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        assertNull(table.put("a", "1"));
        assertEquals("1", table.put("a", "2"));
        assertEquals("2", table.get("a"));
        assertEquals(1, table.size());
    }

    @Test
    void anEntryPushedOutGoesToItsOtherSlot() {
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        table.put("Ann", "1");
        table.put("Dan", "2");
        assertEquals("Dan", table.keyAt(0, table.slotOf(0, "Dan")));
        assertEquals("Ann", table.keyAt(1, table.slotOf(1, "Ann")));
        table.steps().reset();
        assertEquals("1", table.get("Ann"));
        assertEquals(2, table.steps().looks());
    }

    @Test
    void threeKeysWithTheSameTwoSlotsMakeItGrow() {
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        for (String key : List.of("Cat", "Leo", "Ida")) {
            table.put(key, key);
        }
        assertEquals(32, table.capacity());        // at 16 the three still share both slots
        for (String key : List.of("Cat", "Leo", "Ida")) {
            assertEquals(key, table.get(key));
        }
    }

    @Test
    void aThirdKeyWithOneHashIsRefusedAndNothingIsLost() {
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        table.put("AaAa", "1");
        table.put("AaBB", "2");
        assertThrows(IllegalStateException.class, () -> table.put("BBBB", "3"));
        assertEquals("1", table.get("AaAa"));
        assertEquals("2", table.get("AaBB"));
        assertNull(table.get("BBBB"));
        assertEquals(2, table.size());
        assertEquals("1", table.put("AaAa", "again"));
    }

    @Test
    void itBehavesLikeAHashMapOnRandomWork() {
        Random random = new Random(43);
        HashMap<String, String> expected = new HashMap<>();
        GenericCuckooHashTable<String, String> table = new GenericCuckooHashTable<>();
        for (int i = 0; i < 20_000; i++) {
            String key = "k" + random.nextInt(400);
            if (random.nextBoolean()) {
                assertEquals(expected.put(key, "v" + i), table.put(key, "v" + i));
            } else {
                assertEquals(expected.remove(key), table.remove(key));
            }
            String probe = "k" + random.nextInt(400);
            table.steps().reset();
            assertEquals(expected.get(probe), table.get(probe));
            assertTrue(table.steps().looks() <= 2);
            assertEquals(expected.size(), table.size());
        }
    }
}
