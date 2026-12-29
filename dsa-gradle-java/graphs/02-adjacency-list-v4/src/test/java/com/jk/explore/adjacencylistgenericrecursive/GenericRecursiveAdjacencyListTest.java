package com.jk.explore.adjacencylistgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;
import java.util.Set;

import org.junit.jupiter.api.Test;

class GenericRecursiveAdjacencyListTest {

    private static GenericRecursiveAdjacencyList<String> graph(int n, int[]... edges) {
        GenericRecursiveAdjacencyList<String> graph = new GenericRecursiveAdjacencyList<>();
        for (int i = 0; i < n; i++) {
            assertEquals(i, graph.addVertex("v" + i));
        }
        for (int[] edge : edges) {
            assertTrue(graph.addEdge(edge[0], edge[1]));
        }
        return graph;
    }

    @Test
    void anEdgeGoesOnlyOneWay() {
        GenericRecursiveAdjacencyList<String> graph = graph(3, new int[] {0, 2});
        assertTrue(graph.hasEdge(0, 2));
        assertFalse(graph.hasEdge(2, 0));
        assertFalse(graph.addEdge(0, 2));
        assertEquals(1, graph.edges());
        assertTrue(graph.addEdge(2, 0));
        assertEquals(2, graph.edges());
    }

    @Test
    void edgesCanBeRemovedAnywhereInTheList() {
        for (int gone = 1; gone <= 3; gone++) {
            GenericRecursiveAdjacencyList<String> graph = graph(4, new int[] {0, 1}, new int[] {0, 2}, new int[] {0, 3});
            assertTrue(graph.removeEdge(0, gone));
            assertFalse(graph.removeEdge(0, gone));
            for (int to = 1; to <= 3; to++) {
                assertEquals(to != gone, graph.hasEdge(0, to));
            }
            assertTrue(graph.addEdge(0, gone));
            assertEquals(3, graph.edges());
        }
    }

    @Test
    void wrongNumbersAreRefusedAndManyVerticesFit() {
        GenericRecursiveAdjacencyList<String> graph = graph(100);
        assertEquals("v99", graph.vertex(99));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.hasEdge(0, 100));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.addEdge(-1, 0));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.reachableFrom(100));
        assertNull(graph.firstEdge(5));
    }

    @Test
    void theSearchesEndInACircle() {
        GenericRecursiveAdjacencyList<String> graph = graph(6, new int[] {0, 1}, new int[] {1, 3}, new int[] {3, 0}, new int[] {0, 2}, new int[] {4, 0}, new int[] {5, 5});
        assertArrayEquals(new int[] {0, 1, 3, 2}, graph.reachableFrom(0));
        assertArrayEquals(new int[] {4, 0, 1, 3, 2}, graph.reachableFrom(4));
        assertArrayEquals(new int[] {5}, graph.reachableFrom(5));
        assertArrayEquals(new int[] {0, 1, 1, 2, -1, -1}, graph.distancesFrom(0));
    }

    @Test
    void itAgreesWithATableOnRandomGraphs() {
        Random random = new Random(80);
        for (int round = 0; round < 200; round++) {
            int n = 1 + random.nextInt(30);
            GenericRecursiveAdjacencyList<String> graph = graph(n);
            int[][] far = new int[n][n];
            boolean[][] table = new boolean[n][n];
            for (int i = random.nextInt(4 * n); i > 0; i--) {
                int a = random.nextInt(n);
                int b = random.nextInt(n);
                if (random.nextInt(4) == 0) {
                    assertEquals(table[a][b], graph.removeEdge(a, b));
                    table[a][b] = false;
                } else {
                    assertEquals(!table[a][b], graph.addEdge(a, b));
                    table[a][b] = true;
                }
            }
            for (int a = 0; a < n; a++) {
                for (int b = 0; b < n; b++) {
                    assertEquals(table[a][b], graph.hasEdge(a, b));
                    far[a][b] = a == b ? 0 : table[a][b] ? 1 : 1000;
                }
            }
            for (int by = 0; by < n; by++) {
                for (int a = 0; a < n; a++) {
                    for (int b = 0; b < n; b++) {
                        far[a][b] = Math.min(far[a][b], far[a][by] + far[by][b]);
                    }
                }
            }
            int[] distances = graph.distancesFrom(0);
            Set<Integer> reached = new HashSet<>();
            for (int v : graph.reachableFrom(0)) {
                assertTrue(reached.add(v));
            }
            for (int b = 0; b < n; b++) {
                assertEquals(far[0][b] >= 1000 ? -1 : far[0][b], distances[b]);
                assertEquals(distances[b] >= 0, reached.contains(b));
            }
        }
    }
}
