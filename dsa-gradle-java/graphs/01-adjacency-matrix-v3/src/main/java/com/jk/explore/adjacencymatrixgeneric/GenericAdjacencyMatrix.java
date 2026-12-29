package com.jk.explore.adjacencymatrixgeneric;

/**
 * A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an
 * edge between them.
 *
 * <p>The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is
 * marked twice: in the row of the one vertex and in the row of the other.
 *
 * @param <V> the type of the vertices
 */
public final class GenericAdjacencyMatrix<V> {

    private final boolean[][] edge;         // edge[a][b] says whether a and b have an edge
    private final V[] vertices;
    private int size;
    private final StepCounter steps = new StepCounter();

    /** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
    @SuppressWarnings("unchecked")
    public GenericAdjacencyMatrix(int capacity) {
        edge = new boolean[capacity][capacity];
        vertices = (V[]) new Object[capacity];
    }

    public int size() {
        return size;
    }

    public StepCounter steps() {
        return steps;
    }

    /**
     * Adds a vertex without edges. O(1).
     *
     * @return its number
     * @throws IllegalStateException "overflow" when there is no room left
     */
    public int addVertex(V vertex) {
        if (size == vertices.length) {
            throw new IllegalStateException("overflow: the table has only " + size + " rows");
        }
        vertices[size] = vertex;
        return size++;
    }

    public V vertex(int number) {
        check(number);
        return vertices[number];
    }

    /** O(1). */
    public void addEdge(int a, int b) {
        set(a, b, true);
    }

    /** O(1). */
    public void removeEdge(int a, int b) {
        set(a, b, false);
    }

    /** A single look into the table. O(1). */
    public boolean hasEdge(int a, int b) {
        check(a);
        check(b);
        return look(a, b);
    }

    /** The numbers of all vertices that have an edge with this one. The whole row is read, so O(n). */
    public int[] neighbours(int vertex) {
        check(vertex);
        int[] found = new int[size];
        int n = 0;
        for (int other = 0; other < size; other++) {
            if (look(vertex, other)) {
                found[n++] = other;
            }
        }
        return firstOf(found, n);
    }

    /**
     * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
     * back only when there is none. Each row is read once, so O(n squared).
     */
    public int[] reachableFrom(int start) {
        check(start);
        boolean[] seen = new boolean[size];
        int[] order = new int[size];
        int[] way = new int[size];              // the vertices on the way from the start to here
        int[] next = new int[size];             // the column to look at next, for each vertex
        seen[start] = true;
        order[0] = start;
        way[0] = start;
        int visited = 1;
        int length = 1;
        while (length > 0) {
            int vertex = way[length - 1];
            if (next[vertex] == size) {
                length--;                       // the whole row has been read: one step back
                continue;
            }
            int other = next[vertex]++;
            if (look(vertex, other) && !seen[other]) {
                seen[other] = true;
                order[visited++] = other;
                way[length++] = other;
            }
        }
        return firstOf(order, visited);
    }

    private boolean look(int a, int b) {
        steps.look();
        return edge[a][b];
    }

    private void set(int a, int b, boolean value) {
        check(a);
        check(b);
        edge[a][b] = value;
        edge[b][a] = value;
    }

    private void check(int number) {
        if (number < 0 || number >= size) {
            throw new IndexOutOfBoundsException("vertex " + number + " of " + size);
        }
    }

    private static int[] firstOf(int[] numbers, int n) {
        int[] copy = new int[n];
        for (int i = 0; i < n; i++) {
            copy[i] = numbers[i];
        }
        return copy;
    }
}
