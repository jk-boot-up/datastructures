package com.jk.explore.kdtreerecursive;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;
import java.util.Set;

import org.junit.jupiter.api.Test;

class RecursiveKdTreeTest {

    private static Stop at(int x, int y) {
        return new Stop(x + "/" + y, x, y);
    }

    /** Checks that every stop is on the right side of all lines above it. @return the number of nodes */
    private static int check(Node node, boolean byX, int fromX, int toX, int fromY, int toY) {
        if (node == null) {
            return 0;
        }
        int x = node.stop().x();
        int y = node.stop().y();
        assertEquals(byX, node.byX());
        assertTrue(fromX <= x && x <= toX && fromY <= y && y <= toY);
        return 1 + check(node.left(), !byX, fromX, byX ? x : toX, fromY, byX ? toY : y)
                + check(node.right(), !byX, byX ? x : fromX, toX, byX ? fromY : y, toY);
    }

    @Test
    void aTownWithoutStopsHasNoNearest() {
        RecursiveKdTree tree = new RecursiveKdTree();
        assertNull(tree.nearest(1, 1));
        assertEquals("", tree.inside(0, 9, 0, 9));
        tree.insertBalanced(new Stop[0]);
        assertEquals(0, tree.size());
        assertEquals(0, tree.rows());
    }

    @Test
    void onePlaceHoldsOneStop() {
        RecursiveKdTree tree = new RecursiveKdTree();
        assertTrue(tree.insert(at(3, 4)));
        assertFalse(tree.insert(new Stop("other", 3, 4)));
        assertTrue(tree.insert(at(3, 5)));
        assertTrue(tree.insert(at(4, 4)));
        assertEquals(3, tree.size());
        assertEquals("3/4", tree.nearest(3, 4).name());
    }

    @Test
    void manyAtOnceGiveAsFewRowsAsPossible() {
        Stop[] stops = new Stop[127];
        for (int i = 0; i < stops.length; i++) {
            stops[i] = at(i, i);
        }
        RecursiveKdTree tree = new RecursiveKdTree();
        tree.insertBalanced(stops);
        assertEquals(127, tree.size());
        assertEquals(7, tree.rows());
        assertEquals("0/0", stops[0].name());
    }

    @Test
    void farAwayPlacesDoNotOverflow() {
        RecursiveKdTree tree = new RecursiveKdTree();
        tree.insert(at(Integer.MIN_VALUE / 2, 0));
        tree.insert(at(Integer.MAX_VALUE / 2, 0));
        assertEquals(Integer.MAX_VALUE / 2, tree.nearest(Integer.MAX_VALUE / 2, 5).x());
    }

    @Test
    void itAgreesWithAPlainListOnRandomWork() {
        Random random = new Random(113);
        for (int round = 0; round < 200; round++) {
            boolean[][] in = new boolean[20][20];
            RecursiveKdTree tree = new RecursiveKdTree();
            int size = 0;
            Stop[] some = new Stop[random.nextInt(60)];
            for (int i = 0; i < some.length; i++) {
                some[i] = at(random.nextInt(20), random.nextInt(20));
                size += in[some[i].x()][some[i].y()] ? 0 : 1;
                in[some[i].x()][some[i].y()] = true;
            }
            tree.insertBalanced(some);
            for (int i = 0; i < 20; i++) {
                Stop stop = at(random.nextInt(20), random.nextInt(20));
                assertEquals(!in[stop.x()][stop.y()], tree.insert(stop));
                size += in[stop.x()][stop.y()] ? 0 : 1;
                in[stop.x()][stop.y()] = true;
            }
            assertEquals(size, tree.size());
            assertEquals(size, check(tree.root(), true, 0, 20, 0, 20));
            for (int i = 0; i < 20; i++) {
                int px = random.nextInt(24) - 2;
                int py = random.nextInt(24) - 2;
                int toX = px + random.nextInt(8);
                int toY = py + random.nextInt(8);
                int best = Integer.MAX_VALUE;
                Set<String> expected = new HashSet<>();
                for (int x = 0; x < 20; x++) {
                    for (int y = 0; y < 20; y++) {
                        if (in[x][y]) {
                            best = Math.min(best, (x - px) * (x - px) + (y - py) * (y - py));
                            if (px <= x && x <= toX && py <= y && y <= toY) {
                                expected.add(x + "/" + y);
                            }
                        }
                    }
                }
                Stop found = tree.nearest(px, py);
                assertEquals(best, (found.x() - px) * (found.x() - px) + (found.y() - py) * (found.y() - py));
                String names = tree.inside(px, toX, py, toY);
                Set<String> inside = new HashSet<>();
                for (String name : names.split(", ")) {
                    if (!name.isEmpty()) {
                        assertTrue(inside.add(name));
                    }
                }
                assertEquals(expected, inside);
            }
        }
    }
}
