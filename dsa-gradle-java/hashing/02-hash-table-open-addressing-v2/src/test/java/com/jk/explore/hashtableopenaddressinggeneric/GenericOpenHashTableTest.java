package com.jk.explore.hashtableopenaddressinggeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

import java.util.HashMap;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericOpenHashTableTest {

    @Test
    void anEmptyTableHasNothing() {
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        assertNull(table.get("a"));
        assertNull(table.remove("a"));
        assertEquals(0, table.size());
    }

    @Test
    void puttingTheSameKeyAgainReplacesTheValue() {
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        assertNull(table.put("a", "1"));
        assertEquals("1", table.put("a", "2"));
        assertEquals("2", table.get("a"));
        assertEquals(1, table.size());
    }

    @Test
    void probingGoesRoundTheEnd() {
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        for (String key : List.of("OWL3", "SUN3", "RED0")) {        // all at home in slot 7
            assertEquals(7, table.homeOf(key));
            table.put(key, key);
        }
        assertEquals("OWL3", table.slot(7));
        assertEquals("SUN3", table.slot(0));
        assertEquals("RED0", table.slot(1));
        assertEquals("RED0", table.get("RED0"));
    }

    @Test
    void aMarkerKeepsLaterKeysReachableAndIsUsedAgain() {
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        table.put("AaAa", "1");
        table.put("AaBB", "2");
        table.put("BBAa", "3");
        assertEquals("2", table.remove("AaBB"));
        assertEquals("3", table.get("BBAa"));
        int marked = (table.homeOf("AaAa") + 1) % 8;
        assertEquals("(left)", table.slot(marked));
        table.put("BBAa", "again");
        assertEquals("(left)", table.slot(marked), "replacing must not make a second entry");
        table.put("BBBB", "4");
        assertEquals("BBBB", table.slot(marked));
    }

    @Test
    void comingAndGoingForeverNeedsNoMoreRoom() {
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        for (int i = 0; i < 10_000; i++) {
            table.put("k" + i, "v");
            assertEquals("v", table.remove("k" + i));
        }
        assertEquals(8, table.capacity());
        assertEquals(0, table.size());
    }

    @Test
    void itBehavesLikeAHashMapOnRandomWork() {
        Random random = new Random(41);
        HashMap<String, String> expected = new HashMap<>();
        GenericOpenHashTable<String, String> table = new GenericOpenHashTable<>();
        for (int i = 0; i < 20_000; i++) {
            String key = "k" + random.nextInt(400);
            if (random.nextBoolean()) {
                assertEquals(expected.put(key, "v" + i), table.put(key, "v" + i));
            } else {
                assertEquals(expected.remove(key), table.remove(key));
            }
            String probe = "k" + random.nextInt(400);
            assertEquals(expected.get(probe), table.get(probe));
            assertEquals(expected.size(), table.size());
        }
    }
}
