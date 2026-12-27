package com.jk.explore.hashtableseparatechaininggeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

import java.util.HashMap;
import java.util.List;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericChainedHashTableTest {

    @Test
    void anEmptyTableHasNothing() {
        GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
        assertNull(table.get("a"));
        assertNull(table.remove("a"));
        assertEquals(0, table.size());
        assertEquals(8, table.capacity());
    }

    @Test
    void puttingTheSameKeyAgainReplacesTheValue() {
        GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
        assertNull(table.put("a", "1"));
        assertEquals("1", table.put("a", "2"));
        assertEquals("2", table.get("a"));
        assertEquals(1, table.size());
    }

    @Test
    void theHashIsTheOneJavaUses() {
        for (String s : List.of("", "a", "Emma", "Middlemarch", "polygenelubricants", "\u00e9t\u00e9")) {
            assertEquals((s.hashCode() & 0x7fffffff) % 8, new GenericChainedHashTable<String, String>().bucketOf(s));
        }
    }

    @Test
    void keysWithTheSameHashAreKeptApart() {
        GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
        table.put("Aa", "1");
        table.put("BB", "2");
        assertEquals(table.bucketOf("Aa"), table.bucketOf("BB"));
        assertEquals("1", table.get("Aa"));
        assertEquals("2", table.get("BB"));
        assertEquals("1", table.remove("Aa"));
        assertNull(table.get("Aa"));
        assertEquals("2", table.get("BB"));
    }

    @Test
    void anyNodeOfAChainCanBeRemoved() {
        for (int gone = 0; gone < 4; gone++) {
            GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
            for (int i = 0; i < 4; i++) {
                table.put(GenericChainedHashTableDemo.unluckyTitle(i), "v" + i);
            }
            assertEquals("v" + gone, table.remove(GenericChainedHashTableDemo.unluckyTitle(gone)));
            for (int i = 0; i < 4; i++) {
                assertEquals(i == gone ? null : "v" + i, table.get(GenericChainedHashTableDemo.unluckyTitle(i)));
            }
            assertEquals(3, table.longestChain());
        }
    }

    @Test
    void itGrowsWhenThreeQuartersFull() {
        GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
        for (int i = 0; i < 6; i++) {
            table.put("k" + i, "v");
        }
        table.put("k0", "again");
        assertEquals(8, table.capacity());
        table.put("k6", "v");
        assertEquals(16, table.capacity());
        for (int i = 0; i < 7; i++) {
            assertEquals(i == 0 ? "again" : "v", table.get("k" + i));
        }
    }

    @Test
    void itBehavesLikeAHashMapOnRandomWork() {
        Random random = new Random(37);
        HashMap<String, String> expected = new HashMap<>();
        GenericChainedHashTable<String, String> table = new GenericChainedHashTable<>();
        for (int i = 0; i < 20_000; i++) {
            String key = "k" + random.nextInt(400);
            if (random.nextInt(3) > 0) {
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
