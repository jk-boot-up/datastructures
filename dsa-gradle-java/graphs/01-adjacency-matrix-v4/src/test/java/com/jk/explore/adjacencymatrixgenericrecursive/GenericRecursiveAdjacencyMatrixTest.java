package com.jk.explore.adjacencymatrixgenericrecursive;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericRecursiveAdjacencyMatrixTest {

    private static GenericRecursiveAdjacencyMatrix<String> graph(int n, int[]... edges) {
        GenericRecursiveAdjacencyMatrix<String> graph = new GenericRecursiveAdjacencyMatrix<>(n);
        for (int i = 0; i < n; i++) {
            assertEquals(i, graph.addVertex("v" + i));
        }
        for (int[] edge : edges) {
            graph.addEdge(edge[0], edge[1]);
        }
        return graph;
    }

    @Test
    void anEdgeGoesBothWaysAndCanBeRemoved() {
        GenericRecursiveAdjacencyMatrix<String> graph = graph(3, new int[] {0, 2});
        assertTrue(graph.hasEdge(0, 2));
        assertTrue(graph.hasEdge(2, 0));
        assertFalse(graph.hasEdge(0, 1));
        graph.removeEdge(2, 0);
        assertFalse(graph.hasEdge(0, 2));
        assertFalse(graph.hasEdge(2, 0));
    }

    @Test
    void aFullTableAndWrongNumbersAreRefused() {
        GenericRecursiveAdjacencyMatrix<String> graph = graph(2);
        assertEquals("overflow: the table has only 2 rows", assertThrows(IllegalStateException.class, () -> graph.addVertex("x")).getMessage());
        assertThrows(IndexOutOfBoundsException.class, () -> graph.hasEdge(0, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.addEdge(-1, 0));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.reachableFrom(2));
        assertEquals("v1", graph.vertex(1));
    }

    @Test
    void neighboursComeInOrder() {
        GenericRecursiveAdjacencyMatrix<String> graph = graph(5, new int[] {2, 4}, new int[] {2, 0}, new int[] {3, 2}, new int[] {1, 1});
        assertArrayEquals(new int[] {0, 3, 4}, graph.neighbours(2));
        assertArrayEquals(new int[] {1}, graph.neighbours(1));
        assertArrayEquals(new int[] {2}, graph.neighbours(0));
    }

    @Test
    void theSearchGoesDeepFirstAndEndsInACircle() {
        GenericRecursiveAdjacencyMatrix<String> graph = graph(6, new int[] {0, 1}, new int[] {1, 3}, new int[] {3, 0}, new int[] {0, 2}, new int[] {4, 5});
        assertArrayEquals(new int[] {0, 1, 3, 2}, graph.reachableFrom(0));
        assertArrayEquals(new int[] {5, 4}, graph.reachableFrom(5));
    }

    @Test
    void itFindsWhatRepeatedSpreadingFinds() {
        Random random = new Random(79);
        for (int round = 0; round < 200; round++) {
            int n = 1 + random.nextInt(30);
            GenericRecursiveAdjacencyMatrix<String> graph = graph(n);
            for (int i = random.nextInt(2 * n); i > 0; i--) {
                graph.addEdge(random.nextInt(n), random.nextInt(n));
            }
            boolean[] reached = new boolean[n];
            reached[0] = true;
            for (int again = 0; again < n; again++) {
                for (int a = 0; a < n; a++) {
                    for (int b = 0; b < n; b++) {
                        reached[b] |= reached[a] && graph.hasEdge(a, b);
                    }
                }
            }
            int[] order = graph.reachableFrom(0);
            int count = 0;
            for (boolean r : reached) {
                count += r ? 1 : 0;
            }
            assertEquals(count, order.length);
            assertEquals(order.length, Arrays.stream(order).distinct().filter(v -> reached[v]).count());
        }
    }
}
