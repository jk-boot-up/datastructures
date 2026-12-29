package com.jk.explore.edgelistgeneric;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Random;

import org.junit.jupiter.api.Test;

class GenericEdgeListTest {

    private static GenericEdgeList<String> graph(int n, int[]... edges) {
        GenericEdgeList<String> graph = new GenericEdgeList<>(n);
        for (int i = 0; i < n; i++) {
            assertEquals(i, graph.addVertex("v" + i));
        }
        for (int[] edge : edges) {
            graph.addEdge(edge[0], edge[1], edge[2]);
        }
        return graph;
    }

    @Test
    void anEdgeIsFoundFromBothEnds() {
        GenericEdgeList<String> graph = graph(3, new int[] {0, 1, 5}, new int[] {2, 1, 7});
        assertEquals(1, graph.find(1, 2));
        assertEquals(1, graph.find(2, 1));
        assertEquals(-1, graph.find(0, 2));
        assertEquals(new Edge(2, 1, 7), graph.edge(1));
    }

    @Test
    void theLastEdgeTakesTheEmptyPlace() {
        GenericEdgeList<String> graph = graph(3, new int[] {0, 1, 5}, new int[] {1, 2, 7}, new int[] {0, 2, 9});
        assertTrue(graph.removeEdge(1, 0));
        assertFalse(graph.removeEdge(1, 0));
        assertEquals(new Edge(0, 2, 9), graph.edge(0));
        assertTrue(graph.removeEdge(1, 2));
        assertTrue(graph.removeEdge(0, 2));
        assertEquals(0, graph.edges());
        assertEquals(0, graph.shortestNetwork().length);
    }

    @Test
    void wrongNumbersAndTooManyVerticesAreRefused() {
        GenericEdgeList<String> graph = graph(2);
        assertThrows(IllegalStateException.class, () -> graph.addVertex("x"));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.addEdge(0, 2, 1));
        assertThrows(IndexOutOfBoundsException.class, () -> graph.edge(0));
        assertEquals("v1", graph.vertex(1));
    }

    @Test
    void anyListIsSorted() {
        Random random = new Random(81);
        for (int e = 0; e < 200; e++) {
            GenericEdgeList<String> graph = graph(2);
            int[] lengths = new int[e];
            for (int i = 0; i < e; i++) {
                lengths[i] = random.nextInt(50);
                graph.addEdge(0, 1, lengths[i]);
            }
            Arrays.sort(lengths);
            graph.sortByLength();
            for (int i = 0; i < e; i++) {
                assertEquals(lengths[i], graph.edge(i).length());
            }
        }
    }

    /** Tries every choice of edges, and returns the least total length with the most vertices connected. */
    private static int leastByTrying(GenericEdgeList<String> graph, int needed) {
        int least = Integer.MAX_VALUE;
        for (int choice = 0; choice < 1 << graph.edges(); choice++) {
            if (Integer.bitCount(choice) != needed) {
                continue;
            }
            int[] group = new int[graph.size()];
            Arrays.setAll(group, i -> i);
            int joined = 0;
            int total = 0;
            for (int i = 0; i < graph.edges(); i++) {
                if ((choice >> i & 1) == 1) {
                    int one = group[graph.edge(i).a()];
                    int other = group[graph.edge(i).b()];
                    joined += one != other ? 1 : 0;
                    total += graph.edge(i).length();
                    Arrays.setAll(group, k -> group[k] == other ? one : group[k]);
                }
            }
            if (joined == needed) {
                least = Math.min(least, total);
            }
        }
        return least;
    }

    @Test
    void theNetworkIsAsShortAsTheBestOfAllChoices() {
        Random random = new Random(82);
        for (int round = 0; round < 100; round++) {
            int n = 2 + random.nextInt(5);
            GenericEdgeList<String> graph = graph(n);
            for (int i = 1 + random.nextInt(9); i > 0; i--) {
                graph.addEdge(random.nextInt(n), random.nextInt(n), 1 + random.nextInt(20));
            }
            Edge[] network = graph.shortestNetwork();
            int total = 0;
            for (Edge e : network) {
                total += e.length();
            }
            assertEquals(leastByTrying(graph, network.length), total);
            if (network.length < n - 1) {
                assertEquals(Integer.MAX_VALUE, leastByTrying(graph, network.length + 1));
            }
        }
    }
}
