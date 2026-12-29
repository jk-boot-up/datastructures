/**
 * A graph as a table: one row and one column for each vertex, and a mark in each cell whose two vertices have an
 * edge between them.
 *
 * The vertices are numbered from 0 in the order they come in. The edges have no direction, so each one is marked
 * twice: in the row of the one vertex and in the row of the other.
 *
 * The vertex type needs a default value, because new V[capacity] fills every place.
 */
#ifndef ADJACENCY_MATRIX_HPP
#define ADJACENCY_MATRIX_HPP

#include <stdexcept>

template <typename V>
class AdjacencyMatrix {
public:
    /** A graph without vertices, and with room for a fixed number of them. O(capacity squared). */
    explicit AdjacencyMatrix(int capacity)
        : capacity(capacity), edge(new bool[static_cast<size_t>(capacity) * capacity]()), vertices(new V[capacity]) {
    }

    ~AdjacencyMatrix() {
        delete[] edge;
        delete[] vertices;
    }

    AdjacencyMatrix(const AdjacencyMatrix &) = delete;
    AdjacencyMatrix &operator=(const AdjacencyMatrix &) = delete;

    int size() const {
        return count;
    }

    /** Adds a vertex without edges, and returns its number. O(1). */
    int add_vertex(const V &vertex) {
        if (count == capacity) {
            throw std::overflow_error("overflow: the table has no more rows");
        }
        vertices[count] = vertex;
        return count++;
    }

    const V &vertex(int number) const {
        check(number);
        return vertices[number];
    }

    /** O(1). */
    void add_edge(int a, int b) {
        set(a, b, true);
    }

    /** O(1). */
    void remove_edge(int a, int b) {
        set(a, b, false);
    }

    /** A single look into the table. O(1). */
    bool has_edge(int a, int b) const {
        check(a);
        check(b);
        return cell(a, b);
    }

    /**
     * Writes the numbers of all vertices that have an edge with this one to found, which needs room for size() of
     * them, and returns how many there are. The whole row is read, so O(n).
     */
    int neighbours(int vertex, int *found) const {
        check(vertex);
        int n = 0;
        for (int other = 0; other < count; other++) {
            if (cell(vertex, other)) {
                found[n++] = other;
            }
        }
        return n;
    }

    /**
     * All vertices that can be reached from one, in the order of a depth-first search: always on to a new vertex, and
     * back only when there is none. Written to order as in neighbours. Each row is read once, so O(n squared).
     */
    int reachable_from(int start, int *order) const {
        check(start);
        bool *seen = new bool[count]();
        int *way = new int[count];              /* the vertices on the way from the start to here */
        int *next = new int[count]();           /* the column to look at next, for each vertex */
        seen[start] = true;
        order[0] = way[0] = start;
        int visited = 1, length = 1;
        while (length > 0) {
            int vertex = way[length - 1];
            if (next[vertex] == count) {
                length--;                       /* the whole row has been read: one step back */
                continue;
            }
            int other = next[vertex]++;
            if (cell(vertex, other) && !seen[other]) {
                seen[other] = true;
                order[visited++] = way[length++] = other;
            }
        }
        delete[] way;
        delete[] next;
        delete[] seen;
        return visited;
    }

private:
    /** The rows stand one after another in a single array. */
    bool &cell(int a, int b) const {
        return edge[static_cast<size_t>(a) * capacity + b];
    }

    void set(int a, int b, bool value) {
        check(a);
        check(b);
        cell(a, b) = cell(b, a) = value;
    }

    void check(int number) const {
        if (number < 0 || number >= count) {
            throw std::out_of_range("no such vertex");
        }
    }

    int capacity;
    bool *edge;
    V *vertices;
    int count = 0;
};

#endif
