package com.jk.explore.edgelistgeneric;

/**
 * A graph as one list of all its edges, each with its length.
 *
 * <p>The vertices are numbered from 0 in the order they come in. The edges have no direction, and stand in one array,
 * in no special order until they are sorted by their length.
 *
 * @param <V> the type of the vertices
 */
public final class GenericEdgeList<V> {

    private V[] vertices;
    private int size;
    private Edge[] edges = new Edge[4];
    private int edgeCount;
    private final StepCounter steps = new StepCounter();

    @SuppressWarnings("unchecked")
    public GenericEdgeList(int capacity) {
        vertices = (V[]) new Object[capacity];
    }

    public int size() {
        return size;
    }

    public int edges() {
        return edgeCount;
    }

    public StepCounter steps() {
        return steps;
    }

    /** O(1). @return the number of the new vertex */
    public int addVertex(V vertex) {
        if (size == vertices.length) {
            throw new IllegalStateException("overflow: there is only room for " + size + " vertices");
        }
        vertices[size] = vertex;
        return size++;
    }

    public V vertex(int number) {
        check(number, size);
        return vertices[number];
    }

    public Edge edge(int place) {
        check(place, edgeCount);
        return edges[place];
    }

    /** One more entry at the end. Average O(1), worst O(e) when the array has to grow. */
    public void addEdge(int a, int b, int length) {
        check(a, size);
        check(b, size);
        if (edgeCount == edges.length) {
            Edge[] more = new Edge[2 * edgeCount];
            for (int i = 0; i < edgeCount; i++) {
                more[i] = edges[i];
            }
            edges = more;
        }
        edges[edgeCount++] = new Edge(a, b, length);
    }

    /** The place of an edge in the list, or -1. The list is read from the front, so O(e). */
    public int find(int a, int b) {
        for (int i = 0; i < edgeCount; i++) {
            steps.look();
            Edge e = edges[i];
            if (e.a() == a && e.b() == b || e.a() == b && e.b() == a) {
                return i;
            }
        }
        return -1;
    }

    /** The last edge takes the empty place. O(e) to find it, then O(1). @return false if there was no such edge */
    public boolean removeEdge(int a, int b) {
        int place = find(a, b);
        if (place == -1) {
            return false;
        }
        edges[place] = edges[--edgeCount];
        edges[edgeCount] = null;
        return true;
    }

    /**
     * Puts the shortest edge first: a heap sort. The list is made a heap with the longest edge in front, which then
     * changes places with the last one, again and again. O(e log e), without extra space.
     */
    public void sortByLength() {
        for (int i = edgeCount / 2 - 1; i >= 0; i--) {
            sink(i, edgeCount);
        }
        for (int last = edgeCount - 1; last > 0; last--) {
            Edge longest = edges[0];
            edges[0] = edges[last];
            edges[last] = longest;
            sink(0, last);
        }
    }

    private void sink(int place, int end) {
        Edge edge = edges[place];
        while (2 * place + 1 < end) {
            int below = 2 * place + 1;
            if (below + 1 < end && edges[below + 1].length() > edges[below].length()) {
                below++;
            }
            if (edges[below].length() <= edge.length()) {
                break;
            }
            edges[place] = edges[below];
            place = below;
        }
        edges[place] = edge;
    }

    /**
     * The shortest edges that connect everything that can be connected. The list is sorted, and then each edge is taken
     * whose two ends are not connected yet. Every vertex has the number of its group, and when two groups are
     * connected, one of them gets the number of the other. O(e log e + n squared).
     */
    public Edge[] shortestNetwork() {
        sortByLength();
        int[] group = new int[size];
        for (int i = 0; i < size; i++) {
            group[i] = i;
        }
        Edge[] taken = new Edge[size];
        int n = 0;
        for (int i = 0; i < edgeCount; i++) {
            int one = group[edges[i].a()];
            int other = group[edges[i].b()];
            if (one == other) {
                continue;                       // these two are connected already
            }
            taken[n++] = edges[i];
            for (int k = 0; k < size; k++) {
                if (group[k] == other) {
                    group[k] = one;
                }
            }
        }
        Edge[] network = new Edge[n];
        for (int i = 0; i < n; i++) {
            network[i] = taken[i];
        }
        return network;
    }

    private static void check(int number, int end) {
        if (number < 0 || number >= end) {
            throw new IndexOutOfBoundsException(number + " of " + end);
        }
    }
}
