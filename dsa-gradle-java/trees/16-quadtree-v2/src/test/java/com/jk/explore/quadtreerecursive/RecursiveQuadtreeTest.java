package com.jk.explore.quadtreerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;
import java.util.Set;

import org.junit.jupiter.api.Test;

class RecursiveQuadtreeTest {

    private static Tree tree(int x, int y) {
        return new Tree(x + "/" + y, x, y);
    }

    /** Checks the numbers, the places and the splits. @return the number of trees */
    private static int check(Square square, int x, int y, int side) {
        int found = 0;
        if (square.isSplit()) {
            int half = side / 2;
            for (int i = 0; i < 4; i++) {
                found += check(square.quarter(i), x + i % 2 * half, y + i / 2 * half, half);
            }
        } else {
            for (; found < square.count(); found++) {
                Tree tree = square.tree(found);
                assertTrue(x <= tree.x() && tree.x() < x + side && y <= tree.y() && tree.y() < y + side);
            }
        }
        assertEquals(found, square.count());
        assertEquals(found > 4, square.isSplit());
        return found;
    }

    @Test
    void aNewMapIsOneEmptySquare() {
        RecursiveQuadtree map = new RecursiveQuadtree(8);
        assertEquals(0, map.size());
        assertFalse(map.root().isSplit());
        assertNull(map.at(1, 1));
        assertFalse(map.remove(1, 1));
        assertEquals("", map.inside(new Area(0, 7, 0, 7)));
        assertEquals(0, map.count(new Area(0, 7, 0, 7)));
    }

    @Test
    void theSideMustBeAPowerOfTwo() {
        for (int side : new int[] {0, -8, 3, 100, Integer.MIN_VALUE, Integer.MAX_VALUE}) {
            assertThrows(IllegalArgumentException.class, () -> new RecursiveQuadtree(side));
        }
        assertTrue(new RecursiveQuadtree(1).insert(tree(0, 0)));
        assertTrue(new RecursiveQuadtree(1 << 30).insert(tree((1 << 30) - 1, 0)));
    }

    @Test
    void placesOutsideTheMapAreRefused() {
        RecursiveQuadtree map = new RecursiveQuadtree(8);
        assertThrows(IllegalArgumentException.class, () -> map.insert(tree(8, 0)));
        assertThrows(IllegalArgumentException.class, () -> map.insert(tree(0, 8)));
        assertThrows(IllegalArgumentException.class, () -> map.insert(tree(-1, 0)));
        assertThrows(IllegalArgumentException.class, () -> map.insert(tree(0, -1)));
        assertNull(map.at(8, 0));
        assertEquals(0, map.size());
    }

    @Test
    void onePlaceHoldsOneTree() {
        RecursiveQuadtree map = new RecursiveQuadtree(8);
        assertTrue(map.insert(tree(3, 4)));
        assertFalse(map.insert(new Tree("other", 3, 4)));
        assertEquals("3/4", map.at(3, 4).name());
        assertEquals(1, map.size());
    }

    @Test
    void theFifthTreeSplitsAndItsRemovalGathers() {
        RecursiveQuadtree map = new RecursiveQuadtree(1 << 30);
        for (int i = 0; i < 5; i++) {
            assertFalse(map.root().isSplit());
            map.insert(tree(i, 0));
        }
        assertTrue(map.root().isSplit());
        assertEquals(5, check(map.root(), 0, 0, 1 << 30));
        assertTrue(map.remove(2, 0));
        assertFalse(map.root().isSplit());
        assertEquals(4, check(map.root(), 0, 0, 1 << 30));
    }

    @Test
    void aFullMapHoldsEveryPlace() {
        RecursiveQuadtree map = new RecursiveQuadtree(16);
        for (int i = 0; i < 256; i++) {
            assertTrue(map.insert(tree(i / 16, i % 16)));
        }
        assertEquals(256, check(map.root(), 0, 0, 16));
        assertEquals(256, map.count(new Area(-5, 100, -5, 100)));
        for (int i = 0; i < 256; i++) {
            assertTrue(map.remove(i / 16, i % 16));
        }
        assertEquals(0, check(map.root(), 0, 0, 16));
    }

    @Test
    void itAgreesWithAPlainMapOnRandomWork() {
        Random random = new Random(127);
        for (int round = 0; round < 60; round++) {
            boolean[][] in = new boolean[32][32];
            RecursiveQuadtree map = new RecursiveQuadtree(32);
            int width = 4 + random.nextInt(29);
            int size = 0;
            for (int step = 0; step < 200; step++) {
                int x = random.nextInt(width);
                int y = random.nextInt(width);
                boolean adding = random.nextInt(10) < (step < 100 ? 8 : 3);
                assertEquals(in[x][y], map.at(x, y) != null);
                assertEquals(in[x][y] != adding, adding ? map.insert(tree(x, y)) : map.remove(x, y));
                size += (adding ? 1 : 0) - (in[x][y] ? 1 : 0);
                in[x][y] = adding;
                assertEquals(size, map.size());
                assertEquals(size, check(map.root(), 0, 0, 32));

                Area area = new Area(x - 3, x + random.nextInt(12), y - 3, y + random.nextInt(12));
                Set<String> expected = new HashSet<>();
                for (int i = 0; i < 1024; i++) {
                    if (in[i / 32][i % 32] && area.has(tree(i / 32, i % 32))) {
                        expected.add(i / 32 + "/" + i % 32);
                    }
                }
                Set<String> inside = new HashSet<>();
                for (String name : map.inside(area).split(", ")) {
                    if (!name.isEmpty()) {
                        assertTrue(inside.add(name));
                    }
                }
                assertEquals(expected, inside);
                assertEquals(expected.size(), map.count(area));
            }
        }
    }
}
