package com.jk.explore.consistenthashringgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Set;

import org.junit.jupiter.api.Test;

class GenericRecursiveHashRingTest {

    private static GenericRecursiveHashRing<String, String> ring(int points, String... nodes) {
        GenericRecursiveHashRing<String, String> ring = new GenericRecursiveHashRing<>(points);
        for (String node : nodes) {
            ring.add(node);
        }
        return ring;
    }

    private static Map<String, String> owners(GenericRecursiveHashRing<String, String> ring) {
        Map<String, String> owners = new HashMap<>();
        for (int i = 0; i < 2000; i++) {
            owners.put("key " + i, ring.nodeFor("key " + i));
        }
        return owners;
    }

    @Test
    void anEmptyRingHasNoOwner() {
        GenericRecursiveHashRing<String, String> ring = ring(3);
        assertThrows(IllegalStateException.class, () -> ring.nodeFor("a"));
        assertFalse(ring.remove("a"));
    }

    @Test
    void theOnlyNodeOwnsEverything() {
        assertEquals(Set.of("a"), new HashSet<>(owners(ring(1, "a")).values()));
    }

    @Test
    void thePointsAreSorted() {
        GenericRecursiveHashRing<String, String> ring = ring(50, "a", "b", "c");
        assertEquals(150, ring.points());
        for (int i = 1; i < ring.points(); i++) {
            assertTrue(ring.point(i - 1).position() <= ring.point(i).position());
        }
    }

    @Test
    void theOwnerIsTheFirstPointAtOrAfterTheKey() {
        GenericRecursiveHashRing<String, String> ring = ring(10, "a", "b", "c");
        for (int k = 0; k < 2000; k++) {
            String key = "key " + k;
            long position = GenericRecursiveHashRing.position(key.hashCode());
            String expected = ring.point(0).node();
            for (int i = ring.points() - 1; i >= 0 && ring.point(i).position() >= position; i--) {
                expected = ring.point(i).node();
            }
            assertEquals(expected, ring.nodeFor(key));
        }
    }

    @Test
    void addingANodeOnlyMovesKeysToIt() {
        GenericRecursiveHashRing<String, String> ring = ring(100, "a", "b", "c");
        Map<String, String> before = owners(ring);
        ring.add("d");
        int moved = 0;
        for (var entry : owners(ring).entrySet()) {
            if (!entry.getValue().equals(before.get(entry.getKey()))) {
                assertEquals("d", entry.getValue());
                moved++;
            }
        }
        assertTrue(moved > 300 && moved < 700, "moved: " + moved);
    }

    @Test
    void removingTheNodeAgainPutsEveryKeyBack() {
        GenericRecursiveHashRing<String, String> ring = ring(100, "a", "b", "c");
        Map<String, String> before = owners(ring);
        ring.add("d");
        assertTrue(ring.remove("d"));
        assertFalse(ring.remove("d"));
        assertEquals(before, owners(ring));
    }
}
