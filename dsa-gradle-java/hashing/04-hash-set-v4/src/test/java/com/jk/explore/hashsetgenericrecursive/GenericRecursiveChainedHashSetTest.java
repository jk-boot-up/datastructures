package com.jk.explore.hashsetgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveChainedHashSetTest {

    private static GenericRecursiveChainedHashSet<String> of(String... names) {
        GenericRecursiveChainedHashSet<String> set = new GenericRecursiveChainedHashSet<>();
        for (String name : names) {
            assertTrue(set.add(name));
        }
        return set;
    }

    private static void holdsExactly(GenericRecursiveChainedHashSet<String> set, String... names) {
        assertEquals(names.length, set.size());
        for (String name : names) {
            assertTrue(set.contains(name), name);
        }
    }

    @Test
    void anEmptySetHoldsNothing() {
        GenericRecursiveChainedHashSet<String> set = of();
        assertFalse(set.contains("a"));
        assertFalse(set.remove("a"));
        assertEquals("{}", set.toString());
    }

    @Test
    void anElementIsNeverInTwice() {
        GenericRecursiveChainedHashSet<String> set = of("a", "b");
        assertFalse(set.add("a"));
        holdsExactly(set, "a", "b");
        assertTrue(set.remove("a"));
        assertFalse(set.contains("a"));
        assertTrue(set.add("a"));
    }

    @Test
    void anyElementOfAChainCanBeRemoved() {
        String[] sameHash = {"AaAa", "AaBB", "BBAa", "BBBB"};
        for (String gone : sameHash) {
            GenericRecursiveChainedHashSet<String> set = of(sameHash);
            assertTrue(set.remove(gone));
            for (String name : sameHash) {
                assertEquals(!name.equals(gone), set.contains(name));
            }
        }
    }

    @Test
    void unionAndIntersectionLeaveBothSetsAlone() {
        GenericRecursiveChainedHashSet<String> a = of("a", "b", "c");
        GenericRecursiveChainedHashSet<String> b = of("b", "c", "d", "e");
        holdsExactly(a.union(b), "a", "b", "c", "d", "e");
        holdsExactly(a.intersection(b), "b", "c");
        holdsExactly(b.intersection(a), "b", "c");
        holdsExactly(a.intersection(of()));
        holdsExactly(a, "a", "b", "c");
        holdsExactly(b, "b", "c", "d", "e");
    }

    @Test
    void itBehavesLikeAHashSetOnRandomWork() {
        Random random = new Random(47);
        HashSet<String> expected = new HashSet<>();
        GenericRecursiveChainedHashSet<String> set = of();
        for (int i = 0; i < 20_000; i++) {
            String name = "k" + random.nextInt(400);
            assertEquals(expected.contains(name), set.contains(name));
            if (random.nextBoolean()) {
                assertEquals(expected.add(name), set.add(name));
            } else {
                assertEquals(expected.remove(name), set.remove(name));
            }
            assertEquals(expected.size(), set.size());
        }
    }
}
