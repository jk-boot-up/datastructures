package com.jk.explore.adjacencylistgeneric;

/**
 * A graph that keeps, for each vertex, a linked list of the edges that begin there.
 *
 * <p>The vertices are numbered from 0 in the order they come in. The edges have a direction: an edge from a to b
 * says nothing about the way from b to a. Only edges that exist take up space.
 *
 * @param <V> the type of the vertices
 */
public final class GenericAdjacencyList<V> {

    private V[] vertices;
    private Edge[] first;                   // the first edge of each vertex
    private int size;
    private int edges;
    private final StepCounter steps = new StepCounter();

    public GenericAdjacencyList() {
        vertices = array(4);
        first = new Edge[4];
    }

    public int size() {
        return size;
    }

    public int edges() {
        return edges;
    }

    public StepCounter steps() {
        return steps;
    }

    /** Adds a vertex without edges. Average O(1), worst O(n) when the arrays have to grow. @return its number */
    public int addVertex(V vertex) {
        if (size == vertices.length) {
            V[] moreVertices = array(2 * size);
            Edge[] moreFirst = new Edge[2 * size];
            for (int i = 0; i < size; i++) {
                moreVertices[i] = vertices[i];
                moreFirst[i] = first[i];
            }
            vertices = moreVertices;
            first = moreFirst;
        }
        vertices[size] = vertex;
        return size++;
    }

    @SuppressWarnings("unchecked")
    private static <V> V[] array(int length) {
        return (V[]) new Object[length];
    }

    public V vertex(int number) {
        check(number);
        return vertices[number];
    }

    /** The first edge that begins at a vertex, or null; the others follow behind it. */
    public Edge firstEdge(int vertex) {
        check(vertex);
        return first[vertex];
    }

    /** Adds an edge at the end of a list. O(d) for d edges that begin there. @return false if it was there already */
    public boolean addEdge(int from, int to) {
        check(from);
        check(to);
        Edge last = null;
        for (Edge e = first[from]; e != null; e = e.next) {
            if (look(e).to == to) {
                return false;
            }
            last = e;
        }
        if (last == null) {
            first[from] = new Edge(to);
        } else {
            last.next = new Edge(to);
        }
        edges++;
        return true;
    }

    /** Best O(1), average and worst O(d) for d edges that begin there. */
    public boolean hasEdge(int from, int to) {
        check(from);
        check(to);
        for (Edge e = first[from]; e != null; e = e.next) {
            if (look(e).to == to) {
                return true;
            }
        }
        return false;
    }

    /** O(d) for d edges that begin there. @return false if there was no such edge */
    public boolean removeEdge(int from, int to) {
        check(from);
        check(to);
        Edge before = null;
        for (Edge e = first[from]; e != null; e = e.next) {
            if (look(e).to == to) {
                if (before == null) {
                    first[from] = e.next;
                } else {
                    before.next = e.next;
                }
                edges--;
                return true;
            }
            before = e;
        }
        return false;
    }

    /**
     * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
     * back only when there is none. Each vertex and each edge is met once, so O(n + e) for n vertices and e edges.
     */
    public int[] reachableFrom(int start) {
        check(start);
        boolean[] seen = new boolean[size];
        int[] order = new int[size];
        int[] way = new int[size];              // the vertices on the way from the start to here
        Edge[] next = new Edge[size];           // the edge to look at next, for each vertex on the way
        seen[start] = true;
        order[0] = start;
        way[0] = start;
        next[start] = first[start];
        int visited = 1;
        int length = 1;
        while (length > 0) {
            int vertex = way[length - 1];
            Edge e = next[vertex];
            if (e == null) {
                length--;                       // no edge is left here: one step back
                continue;
            }
            next[vertex] = e.next;
            int to = look(e).to;
            if (!seen[to]) {
                seen[to] = true;
                order[visited++] = to;
                way[length++] = to;
                next[to] = first[to];
            }
        }
        return firstOf(order, visited);
    }

    /**
     * The fewest edges from a vertex to each other one, or -1 where no way leads: a breadth-first search, which looks
     * at all vertices one edge away, then two, then three. The queue is an array, since each vertex enters it only once.
     * O(n + e).
     */
    public int[] distancesFrom(int start) {
        check(start);
        int[] distance = new int[size];
        for (int i = 0; i < size; i++) {
            distance[i] = -1;
        }
        int[] queue = new int[size];
        int in = 0;
        distance[start] = 0;
        queue[in++] = start;
        for (int out = 0; out < in; out++) {
            for (Edge e = first[queue[out]]; e != null; e = e.next) {
                if (distance[look(e).to] == -1) {
                    distance[e.to] = distance[queue[out]] + 1;
                    queue[in++] = e.to;
                }
            }
        }
        return distance;
    }

    private Edge look(Edge e) {
        steps.look();
        return e;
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
