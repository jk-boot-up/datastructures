package com.jk.explore.lrucachegeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericLruCacheTest {

    @Test
    void aMissGivesNothing() {
        GenericLruCache<String, String> cache = new GenericLruCache<>(2);
        assertNull(cache.get("a"));
        assertEquals("", cache.toString());
        assertThrows(IllegalArgumentException.class, () -> new GenericLruCache<>(0));
    }

    @Test
    void theLeastRecentlyUsedEntryIsDropped() {
        GenericLruCache<String, String> cache = new GenericLruCache<>(2);
        assertNull(cache.put("a", "1"));
        assertNull(cache.put("b", "2"));
        assertEquals("1", cache.get("a"));
        assertEquals("b", cache.put("c", "3"));
        assertNull(cache.get("b"));
        assertEquals("c, a", cache.toString());
        assertEquals(2, cache.size());
    }

    @Test
    void replacingAValueUsesTheEntryAndDropsNothing() {
        GenericLruCache<String, String> cache = new GenericLruCache<>(2);
        cache.put("a", "1");
        cache.put("b", "2");
        assertNull(cache.put("a", "again"));
        assertEquals("a, b", cache.toString());
        assertEquals("b", cache.put("c", "3"));
        assertEquals("again", cache.get("a"));
    }

    @Test
    void anEntryInTheMiddleCanBecomeTheNewest() {
        GenericLruCache<String, String> cache = new GenericLruCache<>(3);
        for (String key : List.of("a", "b", "c")) {
            cache.put(key, key);
        }
        cache.get("b");
        assertEquals("b, c, a", cache.toString());
        cache.get("b");
        assertEquals("b, c, a", cache.toString());
    }

    @Test
    void aCacheForOneWorks() {
        GenericLruCache<String, String> cache = new GenericLruCache<>(1);
        cache.put("a", "1");
        assertEquals("a", cache.put("b", "2"));
        assertEquals("2", cache.get("b"));
        assertEquals("b", cache.toString());
    }

    @Test
    void itBehavesLikeALinkedHashMapOnRandomWork() {
        Random random = new Random(53);
        LinkedHashMap<String, String> expected = new LinkedHashMap<>(16, 0.75f, true) {
            @Override
            protected boolean removeEldestEntry(Map.Entry<String, String> eldest) {
                return size() > 20;
            }
        };
        GenericLruCache<String, String> cache = new GenericLruCache<>(20);
        for (int i = 0; i < 20_000; i++) {
            String key = "k" + random.nextInt(40);
            if (random.nextBoolean()) {
                expected.put(key, "v" + i);
                cache.put(key, "v" + i);
            } else {
                assertEquals(expected.get(key), cache.get(key));
            }
            List<String> newestFirst = new ArrayList<>(expected.keySet());
            Collections.reverse(newestFirst);
            assertEquals(String.join(", ", newestFirst), cache.toString());
        }
    }
}
